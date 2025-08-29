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

	void createPipelineLayout(const std::vector<VkDescriptorSetLayout>& descriptorSetLayouts);
	void createPipeline(VkRenderPass renderPass);

public:
	PipelineManager2D(Device& device, VkRenderPass renderPass, const std::vector<VkDescriptorSetLayout>& descriptorSetLayouts);
	~PipelineManager2D();

	void render(VkCommandBuffer commandBuffer, std::vector<SceneObject2D>& sceneObjects, const std::vector<VkDescriptorSet>& descriptorSets);

	PipelineManager2D(const PipelineManager2D& other) = delete;
	PipelineManager2D& operator=(const PipelineManager2D& other) = delete;
	PipelineManager2D(PipelineManager2D&& other) = delete;
	PipelineManager2D& operator=(PipelineManager2D&& other) = delete;
};

#endif // PIPELINEMANAGER2D_HPP
