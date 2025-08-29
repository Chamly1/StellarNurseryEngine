#ifndef DESCRIPTORWRITER_HPP
#define DESCRIPTORWRITER_HPP

#include "Descriptor/DescriptorSetLayout.hpp"
#include "Descriptor/DescriptorPool.hpp"

class DescriptorWriter {
private:
	DescriptorSetLayout& mSetLayout;
	DescriptorPool& mPool;
	std::vector<VkWriteDescriptorSet> mWrites;

	DescriptorWriter(DescriptorSetLayout& setLayout, DescriptorPool& pool);
	void update(VkDescriptorSet& set);

public:
	
	static DescriptorWriter create(DescriptorSetLayout& setLayout, DescriptorPool& pool);

	DescriptorWriter&& writeBuffer(uint32_t binding, VkDescriptorBufferInfo* bufferInfo) &&;
	DescriptorWriter&& writeImage(uint32_t binding, VkDescriptorImageInfo* imageInfo) &&;
	
	bool build(VkDescriptorSet& set);

	DescriptorWriter(DescriptorWriter&& other) = default;
	DescriptorWriter& operator=(DescriptorWriter&& other) = default;

	DescriptorWriter(const DescriptorWriter& other) = delete;
	DescriptorWriter& operator=(const DescriptorWriter& other) = delete;

};

#endif // DESCRIPTORWRITER_HPP
