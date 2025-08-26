#include "Application.hpp"
#include "PipelineManager2D.hpp"
#include "Camera2D.hpp"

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
	loadSceneObject2D();
}

Application::~Application() {

}

void Application::run() {
	// TODO: should it be created here, or be a class' field?
	PipelineManager2D pipelineManager2D{ mDevice, mRenderer.getSwapChainRenderPass() };
	Camera2D camera{ WIDTH, HEIGHT };

	while (!mWindow.shouldClose()) {
		// TODO: move to the Window class?
		glfwPollEvents();
		
		if (VkCommandBuffer commandBuffer = mRenderer.beginFrame()) {

			// beginFrame() and beginSwapChainRenderPass(), endSwapChainRenderPass()
			// and endFrame() not combined to have control over that functionality to
			// be able in the future easely integrate multiple render passes like
			// reflection, shadows and post processing effects

			mRenderer.beginSwapChainRenderPass(commandBuffer);
			pipelineManager2D.render(commandBuffer, mSceneObject2Ds, camera);
			mRenderer.endSwapChainRenderPass(commandBuffer);
			mRenderer.endFrame();
		}
	}

	vkDeviceWaitIdle(mDevice.device());
}
