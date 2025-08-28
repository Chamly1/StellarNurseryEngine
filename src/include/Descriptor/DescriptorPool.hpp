#ifndef DESCRIPTORPOOL_HPP
#define DESCRIPTORPOOL_HPP

#include "Device.hpp"

#include <memory>

class DescriptorPool {
private:
	Device& mDevice;
	VkDescriptorPool mDescriptorPool;

public:
	class Builder {
	private:
		Device& mDevice;
		std::vector<VkDescriptorPoolSize> mPoolSizes{};
		uint32_t mMaxSets = 1000;
		VkDescriptorPoolCreateFlags mPoolFlags = 0;

	public:
		Builder(Device& device) : mDevice{ device } {}

		Builder& addPoolSize(VkDescriptorType descriptorType, uint32_t count);
		Builder& setPoolFlags(VkDescriptorPoolCreateFlags flags);
		Builder& setMaxSets(uint32_t count);
		std::unique_ptr<DescriptorPool> build() const;

	};

	DescriptorPool(Device& device, uint32_t maxSets, VkDescriptorPoolCreateFlags poolFlags, const std::vector<VkDescriptorPoolSize>& poolSizes);
	~DescriptorPool();

	bool allocateDescriptorSet(const VkDescriptorSetLayout descriptorSetLayout, VkDescriptorSet& descriptorSet) const;
	void freeDescriptorSets(std::vector<VkDescriptorSet>& descriptorSets) const;
	void resetPoll();

	DescriptorPool(const DescriptorPool& other) = delete;
	DescriptorPool& operator=(const DescriptorPool& other) = delete;
	DescriptorPool(DescriptorPool&& other) = delete;
	DescriptorPool& operator=(DescriptorPool&& other) = delete;

	friend class DescriptorWriter;
};

#endif // DESCRIPTORPOOL_HPP
