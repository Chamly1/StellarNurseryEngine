#include "Application.hpp"
#include "PipelineManager2D.hpp"
#include "Camera2D.hpp"
#include "Descriptor/DescriptorSetLayout.hpp"
#include "Descriptor/DescriptorWriter.hpp"

struct Ubo2D {
	glm::mat4 projectionMatrix{ 1.f };
};

void Application::loadSceneObject2D() {

	std::vector<Vertex> vertices{
		{{0.0, 100.f}, {1.0, 0.0, 0.0}},
		{{100.f, 0.0}, {0.0, 1.0, 0.0}},
		{{0.0, 0.0}, {0.0, 0.0, 1.0}}
	};

	std::shared_ptr<Model> model = std::make_shared<Model>(mDevice, vertices);

	SceneObject2D sceneObject2D{};
	sceneObject2D.model = model;
	sceneObject2D.color = glm::vec3(1.f, 0.f, 0.f);
	sceneObject2D.transform = Transform2D();
	sceneObject2D.transform.translation = glm::vec2(WIDTH / 2, HEIGHT / 2);

	mSceneObject2Ds.push_back(std::move(sceneObject2D));
}

Application::Application() {
	// TODO: optimize that for UI we only need one UBO, not MAX_FRAMES_IN_FLIGHT and it updates only one time at initialization
	mDescriptorPool = DescriptorPool::Builder(mDevice)
		.setMaxSets(SwapChain::MAX_FRAMES_IN_FLIGHT)
		.addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, SwapChain::MAX_FRAMES_IN_FLIGHT)
		.build();
	loadSceneObject2D();
}

Application::~Application() {

}

void Application::run() {
	// TODO: move descriptors/unifoms management to a separate function?

	// TODO: optimize that for UI we only need one UBO, not MAX_FRAMES_IN_FLIGHT and it updates only one time at initialization
	std::vector<std::unique_ptr<Buffer>> ubo2DBuffers(SwapChain::MAX_FRAMES_IN_FLIGHT);
	for (int i = 0; i < ubo2DBuffers.size(); i++) {
		ubo2DBuffers[i] = std::make_unique<Buffer>(
			mDevice,
			sizeof(Ubo2D),
			VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
		);
		ubo2DBuffers[i]->map();
	}
	Ubo2D ubo2D{};

	std::unique_ptr<DescriptorSetLayout> descriptorSetLayout = DescriptorSetLayout::Builder(mDevice)
		.addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT)
		.build();

	std::vector<VkDescriptorSet> descriptorSets(SwapChain::MAX_FRAMES_IN_FLIGHT);
	for (int i = 0; i < SwapChain::MAX_FRAMES_IN_FLIGHT; i++) {
		VkDescriptorBufferInfo descriptorBufferInfo = ubo2DBuffers[i]->descriptorInfo();
		DescriptorWriter::create(*descriptorSetLayout, *mDescriptorPool)
			.writeBuffer(0, &descriptorBufferInfo)
			.build(descriptorSets[i]);
	}

	// TODO: should it be created here, or be a class' field?
	std::vector<VkDescriptorSetLayout> descriptorSetLayouts{ descriptorSetLayout->getDescriptorSetLayout() };
	PipelineManager2D pipelineManager2D{ mDevice, mRenderer.getSwapChainRenderPass(), descriptorSetLayouts };
	Camera2D camera{ WIDTH, HEIGHT };

	// TODO: refactor this mess or this is good?
	std::vector<std::vector<VkDescriptorSet>> descriptorSetsPerFrame(SwapChain::MAX_FRAMES_IN_FLIGHT);
	for (int i = 0; i < SwapChain::MAX_FRAMES_IN_FLIGHT; i++) {
		descriptorSetsPerFrame[i].push_back(descriptorSets[i]);
	}

	while (!mWindow.shouldClose()) {
		// TODO: move to the Window class?
		glfwPollEvents();
		
		if (VkCommandBuffer commandBuffer = mRenderer.beginFrame()) {
			int frameIndex = mRenderer.getFrameIndex();

			// update
			ubo2D.projectionMatrix = camera.getProjectionMatrix();
			ubo2DBuffers[frameIndex]->write(&ubo2D, sizeof(ubo2D));

			// render

			// beginFrame() and beginSwapChainRenderPass(), endSwapChainRenderPass()
			// and endFrame() not combined to have control over that functionality to
			// be able in the future easely integrate multiple render passes like
			// reflection, shadows and post processing effects

			mRenderer.beginSwapChainRenderPass(commandBuffer);
			pipelineManager2D.render(commandBuffer, mSceneObject2Ds, descriptorSetsPerFrame[frameIndex]);
			mRenderer.endSwapChainRenderPass(commandBuffer);
			mRenderer.endFrame();
		}
	}

	vkDeviceWaitIdle(mDevice.device());
}
