#include "Application.hpp"

void Application::loadSceneObject2D() {
	std::vector<Vertex> vertices{
		{{0.0, -0.5}, {1.0, 0.0, 0.0}},
		{{0.5, 0.5}, {0.0, 1.0, 0.0}},
		{{-0.5, 0.5}, {0.0, 0.0, 1.0}}
	};

	std::shared_ptr<Model> model = std::make_shared<Model>(mDevice, vertices);

	mSceneObject2D = std::make_unique<SceneObject2D>();
	mSceneObject2D->model = model;
	mSceneObject2D->color = glm::vec3(1.f, 0.f, 0.f);
	mSceneObject2D->transform = Transform2D();
}

void Application::createPipelineLayout() {
	VkPushConstantRange pushConstantRange{};
	pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT; // | VK_SHADER_STAGE_FRAGMENT_BIT
	pushConstantRange.offset = 0;
	pushConstantRange.size = sizeof(glm::mat4);

	VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
	pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipelineLayoutInfo.setLayoutCount = 0;
	pipelineLayoutInfo.pSetLayouts = nullptr;
	pipelineLayoutInfo.pushConstantRangeCount = 1;
	pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

	if (vkCreatePipelineLayout(mDevice.device(), &pipelineLayoutInfo, nullptr, &mPipelineLayout) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create pipeline layout!");
	}
}

void Application::createPipeline() {
	PipelineConfigInfo pipelineConfig{};
	Pipeline::getDefaultPipelineConfigInfo(pipelineConfig);
	pipelineConfig.renderPass = mRenderer.getSwapChainRenderPass();
	pipelineConfig.pipelineLayout = mPipelineLayout;

	mPipeline = std::make_unique<Pipeline>(
		mDevice,
		"./resources/shaders/triangle.vert.spv",
		"./resources/shaders/triangle.frag.spv",
		pipelineConfig);
}

void Application::renderSceneObject2D(VkCommandBuffer commandBuffer) {
	mPipeline->bind(commandBuffer);
	mSceneObject2D->model->bind(commandBuffer);
	mSceneObject2D->transform.rotation = 1.f;

	glm::mat4 modelMatrix = mSceneObject2D->transform.calculateModelMatrix();
	vkCmdPushConstants(commandBuffer, mPipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(modelMatrix), &modelMatrix);
	
	mSceneObject2D->model->draw(commandBuffer);
}

Application::Application() {
	loadSceneObject2D();
	createPipelineLayout();
	createPipeline();
}

Application::~Application() {
	vkDestroyPipelineLayout(mDevice.device(), mPipelineLayout, nullptr);
}

void Application::run() {
	while (!mWindow.shouldClose()) {
		glfwPollEvents();
		
		if (VkCommandBuffer commandBuffer = mRenderer.beginFrame()) {

			// beginFrame() and beginSwapChainRenderPass(), endSwapChainRenderPass()
			// and endFrame() not combined to have control over that functionality to
			// be able in the future easely integrate multiple render passes like
			// reflection, shadows and post processing effects

			mRenderer.beginSwapChainRenderPass(commandBuffer);
			renderSceneObject2D(commandBuffer);
			mRenderer.endSwapChainRenderPass(commandBuffer);
			mRenderer.endFrame();
		}
	}

	vkDeviceWaitIdle(mDevice.device());
}
