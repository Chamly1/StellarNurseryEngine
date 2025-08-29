#include "Descriptor/DescriptorWriter.hpp"

#include <cassert>

DescriptorWriter::DescriptorWriter(DescriptorSetLayout& setLayout, DescriptorPool& pool) :
	mSetLayout{ setLayout },
	mPool{ pool } {

}

void DescriptorWriter::update(VkDescriptorSet& set) {
	for (auto& write : mWrites) {
		write.dstSet = set;
	}
	vkUpdateDescriptorSets(mPool.mDevice.device(), mWrites.size(), mWrites.data(), 0, nullptr);
}

DescriptorWriter DescriptorWriter::create(DescriptorSetLayout& setLayout, DescriptorPool& pool) {
	return DescriptorWriter(setLayout, pool);
}

DescriptorWriter&& DescriptorWriter::writeBuffer(uint32_t binding, VkDescriptorBufferInfo* bufferInfo) && {
	assert(mSetLayout.mBindings.count(binding) == 1 && "Layout does not contain specified binding");

	auto& bindingDescription = mSetLayout.mBindings[binding];

	assert(bindingDescription.descriptorCount == 1 &&
		"Binding single descriptor info, but binding expects multiple");

	VkWriteDescriptorSet write{};
	write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	write.descriptorType = bindingDescription.descriptorType;
	write.dstBinding = binding;
	write.pBufferInfo = bufferInfo;
	write.descriptorCount = 1;

	mWrites.push_back(write);
	return std::move(*this);
}

DescriptorWriter&& DescriptorWriter::writeImage(uint32_t binding, VkDescriptorImageInfo* imageInfo) && {
	assert(mSetLayout.mBindings.count(binding) == 1 && "Layout does not contain specified binding");

	auto& bindingDescription = mSetLayout.mBindings[binding];

	assert(
		bindingDescription.descriptorCount == 1 &&
		"Binding single descriptor info, but binding expects multiple");

	VkWriteDescriptorSet write{};
	write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	write.descriptorType = bindingDescription.descriptorType;
	write.dstBinding = binding;
	write.pImageInfo = imageInfo;
	write.descriptorCount = 1;

	mWrites.push_back(write);
	return std::move(*this);
}

bool DescriptorWriter::build(VkDescriptorSet& set) {
	bool success = mPool.allocateDescriptorSet(mSetLayout.getDescriptorSetLayout(), set);
	if (!success) {
		return false;
	}
	update(set);
	return true;
}
