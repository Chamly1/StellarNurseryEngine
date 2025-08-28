#include "Descriptor/DescriptorPool.hpp"

#include <stdexcept>

// *************** DescriptorPool::Builder *********************

DescriptorPool::Builder& DescriptorPool::Builder::addPoolSize(VkDescriptorType descriptorType, uint32_t count) {
	mPoolSizes.push_back({ descriptorType, count });
	return *this;
}

DescriptorPool::Builder& DescriptorPool::Builder::setPoolFlags(VkDescriptorPoolCreateFlags flags) {
	mPoolFlags = flags;
	return *this;
}

DescriptorPool::Builder& DescriptorPool::Builder::setMaxSets(uint32_t count) {
	mMaxSets = count;
	return *this;
}

std::unique_ptr<DescriptorPool> DescriptorPool::Builder::build() const {
	return std::make_unique<DescriptorPool>(mDevice, mMaxSets, mPoolFlags, mPoolSizes);
}

// *************** DescriptorPool *********************

DescriptorPool::DescriptorPool(Device& device, uint32_t maxSets, VkDescriptorPoolCreateFlags poolFlags, const std::vector<VkDescriptorPoolSize>& poolSizes) :
	mDevice{ device } {
	VkDescriptorPoolCreateInfo descriptorPoolInfo{};
	descriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	descriptorPoolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
	descriptorPoolInfo.pPoolSizes = poolSizes.data();
	descriptorPoolInfo.maxSets = maxSets;
	descriptorPoolInfo.flags = poolFlags;

	if (vkCreateDescriptorPool(mDevice.device(), &descriptorPoolInfo, nullptr, &mDescriptorPool) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create descriptor pool!");
	}
}

DescriptorPool::~DescriptorPool() {
	vkDestroyDescriptorPool(mDevice.device(), mDescriptorPool, nullptr);
}

bool DescriptorPool::allocateDescriptorSet(const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet& descriptorSet) const {
	VkDescriptorSetAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	allocInfo.descriptorPool = mDescriptorPool;
	allocInfo.pSetLayouts = &descriptorSetLayout;
	allocInfo.descriptorSetCount = 1;

	// TODO: create a "DescriptorPoolManager" class that handles this case, and builds a new pool whenever an old pool fills up
	// https://vkguide.dev/docs/extra-chapter/abstracting_descriptors/
	if (vkAllocateDescriptorSets(mDevice.device(), &allocInfo, &descriptorSet) != VK_SUCCESS) {
		return false;
	}
	return true;
}

void DescriptorPool::freeDescriptorSets(std::vector<VkDescriptorSet>& descriptorSets) const {
	vkFreeDescriptorSets(mDevice.device(), mDescriptorPool, static_cast<uint32_t>(descriptorSets.size()), descriptorSets.data());
}

void DescriptorPool::resetPoll() {
	vkResetDescriptorPool(mDevice.device(), mDescriptorPool, 0);
}
