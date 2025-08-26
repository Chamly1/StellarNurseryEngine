#ifndef PIPELINEMANAGER2D_HPP
#define PIPELINEMANAGER2D_HPP

#include "Device.hpp"
#include "Pipeline.hpp"
#include "SceneObject2D.hpp"
#include "Camera2D.hpp"

#include <memory>

class PipelineManager2D {
private:
	Device& mDevice;
	std::unique_ptr<Pipeline> mPipeline;
	VkPipelineLayout mPipelineLayout;

	void createPipelineLayout();
	void createPipeline(VkRenderPass renderPass);

public:
	PipelineManager2D(Device& device, VkRenderPass renderPass);
	~PipelineManager2D();

	void render(VkCommandBuffer commandBuffer, std::vector<SceneObject2D>& sceneObjects, const Camera2D& camera);

	PipelineManager2D(const PipelineManager2D& other) = delete;
	PipelineManager2D& operator=(const PipelineManager2D& other) = delete;
	PipelineManager2D(PipelineManager2D&& other) = delete;
	PipelineManager2D& operator=(PipelineManager2D&& other) = delete;
};

#endif // PIPELINEMANAGER2D_HPP
