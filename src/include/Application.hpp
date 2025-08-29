#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "Window.hpp"
#include "Device.hpp"
#include "Renderer.hpp"
#include "SceneObject2D.hpp"
#include "Descriptor/DescriptorPool.hpp"

#include <vector>

class Application {
private:
	const int WIDTH = 800;
	const int HEIGHT = 600;
	const char* APPLICATION_NAME = "Title";
	const char* ENGINE_NAME = "Stellar Nursery Engine";

	Window mWindow{ WIDTH, HEIGHT, APPLICATION_NAME };
	Device mDevice{ mWindow };
	Renderer mRenderer{ mWindow, mDevice };

	std::unique_ptr<DescriptorPool> mDescriptorPool;
	std::vector<SceneObject2D> mSceneObject2Ds;

	void loadSceneObject2D();

public:
	Application();
	~Application();

	void run();

	Application(const Application& other) = delete;
	Application& operator=(const Application& other) = delete;
	Application(Application&& other) = delete;
	Application& operator=(Application&& other) = delete;
};

#endif // APPLICATION_HPP
