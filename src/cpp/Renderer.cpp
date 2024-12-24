#include "Renderer.hpp"

#include <cassert>

void Renderer::createCommandBuffers() {
	mCommandBuffers.resize(mSwapChain->MAX_FRAMES_IN_FLIGHT);

	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.commandPool = mDevice.getCommandPool();
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandBufferCount = static_cast<uint32_t>(mCommandBuffers.size());

	if (vkAllocateCommandBuffers(mDevice.device(), &allocInfo, mCommandBuffers.data()) != VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate command buffers!");
	}
}

Renderer::Renderer(Window& window, Device& device) :
	mWindow(window),
	mDevice(device) {

	mSwapChain = std::make_unique<SwapChain>(mDevice, mWindow.getExtent());

	createCommandBuffers();
}

Renderer::~Renderer() {
	vkFreeCommandBuffers(
		mDevice.device(),
		mDevice.getCommandPool(),
		static_cast<uint32_t>(mCommandBuffers.size()),
		mCommandBuffers.data());
	mCommandBuffers.clear();
}

VkCommandBuffer Renderer::beginFrame() {
	assert(!mIsFrameStarted && "Can't call beginFrame while already in progress");

	VkResult res = mSwapChain->acquireNextImage(&mCurrentImageIndex);
	if (res != VK_SUCCESS && res != VK_SUBOPTIMAL_KHR) {
		throw std::runtime_error("Failed to aquire swap chain image!");
	}

	mIsFrameStarted = true;

	VkCommandBuffer commandBuffer = getCurrentCommandBuffer();
	// TODO: Sould I need to do that here?
	vkResetCommandBuffer(commandBuffer, 0);
	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	beginInfo.flags = 0; // Optional
	beginInfo.pInheritanceInfo = nullptr; // Optional

	if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
		throw std::runtime_error("Failed to begin recording command buffer!");
	}

	return commandBuffer;
}

void Renderer::endFrame() {
	assert(mIsFrameStarted && "Can't call endFrame while frame is not in progress");

	VkCommandBuffer commandBuffer = getCurrentCommandBuffer();
	if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
		throw std::runtime_error("Failed to record command buffer!");
	}

	VkResult res = mSwapChain->submitCommandBuffer(&commandBuffer, mCurrentImageIndex);
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to present swap chain image!");
	}

	mIsFrameStarted = false;
}

void Renderer::beginSwapChainRenderPass(VkCommandBuffer commandBuffer) {
	assert(mIsFrameStarted && "Can't call beginSwapChainRenderPass if frame is not in progress");
	assert(
		commandBuffer == getCurrentCommandBuffer() &&
		"Can't begin render pass on command buffer from a different frame");

	VkRenderPassBeginInfo renderPassInfo{};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	renderPassInfo.renderPass = mSwapChain->getRenderPass();
	renderPassInfo.framebuffer = mSwapChain->getFrameBuffer(mCurrentImageIndex);
	renderPassInfo.renderArea.offset = { 0, 0 };
	renderPassInfo.renderArea.extent = mSwapChain->getSwapChainExtent();
	VkClearValue clearColor = VkClearValue{ VkClearColorValue{ { 0.0f, 0.0f, 0.0f, 1.0f } } };
	renderPassInfo.clearValueCount = 1;
	renderPassInfo.pClearValues = &clearColor;

	vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

	VkViewport viewport = VkViewport();
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = mSwapChain->getWidth();
	viewport.height = mSwapChain->getHeight();
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;
	vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

	VkRect2D scissor = VkRect2D();
	scissor.offset = { 0, 0 };
	scissor.extent = mSwapChain->getSwapChainExtent();
	vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
}

void Renderer::endSwapChainRenderPass(VkCommandBuffer commandBuffer) {
	assert(mIsFrameStarted && "Can't call endSwapChainRenderPass if frame is not in progress");
	assert(
		commandBuffer == getCurrentCommandBuffer() &&
		"Can't end render pass on command buffer from a different frame");

	vkCmdEndRenderPass(commandBuffer);
}

VkRenderPass Renderer::getSwapChainRenderPass() const {
	return mSwapChain->getRenderPass();
}

bool Renderer::isFrameInProgress() const {
	return mIsFrameStarted;
}

VkCommandBuffer Renderer::getCurrentCommandBuffer() const {
	assert(mIsFrameStarted && "Cannot get command buffer when frame not in progress");
	return mCommandBuffers[mSwapChain->getCurrentFrame()];
}

int Renderer::getFrameIndex() const {
	assert(mIsFrameStarted && "Cannot get frame index when frame not in progress");
	return mSwapChain->getCurrentFrame();
}
