#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Window.hpp"
#include "Device.hpp"
#include "SwapChain.hpp"

#include <memory>
#include <vector>

class Renderer {
private:
	Window& mWindow;
	Device& mDevice;
	// TODO: should it be unique_prt? Is it to facilitate window resizing handling?
	std::unique_ptr<SwapChain> mSwapChain;
	std::vector<VkCommandBuffer> mCommandBuffers;

	uint32_t mCurrentImageIndex;
	bool mIsFrameStarted = false;

	void createCommandBuffers();

public:
	Renderer(Window& window, Device& device);
	~Renderer();

	VkCommandBuffer beginFrame();
	void endFrame();
	void beginSwapChainRenderPass(VkCommandBuffer commandBuffer);
	void endSwapChainRenderPass(VkCommandBuffer commandBuffer);

	VkRenderPass getSwapChainRenderPass() const;
	bool isFrameInProgress() const;
	VkCommandBuffer getCurrentCommandBuffer() const;
	int getFrameIndex() const;

	Renderer(const Renderer& other) = delete;
	Renderer& operator=(const Renderer& other) = delete;
	Renderer(Renderer&& other) = delete;
	Renderer& operator=(Renderer&& other) = delete;
};

#endif // RENDERER_HPP
