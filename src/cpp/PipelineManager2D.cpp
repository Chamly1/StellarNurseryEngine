#include "PipelineManager2D.hpp"

#include <stdexcept>

void PipelineManager2D::createPipelineLayout(const std::vector<VkDescriptorSetLayout>& descriptorSetLayouts) {
	VkPushConstantRange pushConstantRange{};
	pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT; // | VK_SHADER_STAGE_FRAGMENT_BIT
	pushConstantRange.offset = 0;
	pushConstantRange.size = sizeof(glm::mat4);

	VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
	pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
	pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
	pipelineLayoutInfo.pushConstantRangeCount = 1;
	pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

	if (vkCreatePipelineLayout(mDevice.device(), &pipelineLayoutInfo, nullptr, &mPipelineLayout) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create pipeline layout!");
	}
}

void PipelineManager2D::createPipeline(VkRenderPass renderPass) {
	PipelineConfigInfo pipelineConfig{};
	Pipeline::getDefaultPipelineConfigInfo(pipelineConfig);
	pipelineConfig.renderPass = renderPass;
	pipelineConfig.pipelineLayout = mPipelineLayout;

	mPipeline = std::make_unique<Pipeline>(
		mDevice,
		"./resources/shaders/triangle.vert.spv",
		"./resources/shaders/triangle.frag.spv",
		pipelineConfig);
}

PipelineManager2D::PipelineManager2D(Device& device, VkRenderPass renderPass, const std::vector<VkDescriptorSetLayout>& descriptorSetLayouts) :
	mDevice{device} {

	createPipelineLayout(descriptorSetLayouts);
	createPipeline(renderPass);
}

PipelineManager2D::~PipelineManager2D() {
	vkDestroyPipelineLayout(mDevice.device(), mPipelineLayout, nullptr);
}

void PipelineManager2D::render(VkCommandBuffer commandBuffer, std::vector<SceneObject2D>& sceneObjects, const std::vector<VkDescriptorSet>& descriptorSets) {
	mPipeline->bind(commandBuffer);

	vkCmdBindDescriptorSets(
		commandBuffer,
		VK_PIPELINE_BIND_POINT_GRAPHICS,
		mPipelineLayout,
		0,
		static_cast<uint32_t>(descriptorSets.size()),
		descriptorSets.data(),
		0,
		nullptr
	);

	for (SceneObject2D& sceneObject : sceneObjects) {
		sceneObject.model->bind(commandBuffer);

		glm::mat4 modelMatrix = sceneObject.transform.calculateModelMatrix();
		vkCmdPushConstants(commandBuffer, mPipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(modelMatrix), &modelMatrix);

		sceneObject.model->draw(commandBuffer);
	}
}