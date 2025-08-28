#ifndef DESCRIPTORWRITER_HPP
#define DESCRIPTORWRITER_HPP

#include "Descriptor/DescriptorSetLayout.hpp"
#include "Descriptor/DescriptorPool.hpp"

class DescriptorWriter {
private:
	DescriptorSetLayout& mSetLayout;
	DescriptorPool& mPool;
	std::vector<VkWriteDescriptorSet> mWrites;

public:
	DescriptorWriter(DescriptorSetLayout& setLayout, DescriptorPool& pool);

	DescriptorWriter& writeBuffer(uint32_t binding, VkDescriptorBufferInfo* bufferInfo);
	DescriptorWriter& writeImage(uint32_t binding, VkDescriptorImageInfo* imageInfo);

	bool build(VkDescriptorSet& set);
	void update(VkDescriptorSet& set);

	DescriptorWriter(const DescriptorWriter& other) = delete;
	DescriptorWriter& operator=(const DescriptorWriter& other) = delete;
	DescriptorWriter(DescriptorWriter&& other) = delete;
	DescriptorWriter& operator=(DescriptorWriter&& other) = delete;

};

#endif // DESCRIPTORWRITER_HPP
