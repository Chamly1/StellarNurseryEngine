#include "Buffer.hpp"

#include <cassert>
#include <cstring>
#include <stdexcept>
#include <iostream>

VkDeviceSize Buffer::getAlignment(VkDeviceSize instanceSize, VkDeviceSize minOffsetAlignment) {
	// only works when minOffsetAlignment is power of two
	if (minOffsetAlignment > 0) {
		return (instanceSize + minOffsetAlignment - 1) & ~(minOffsetAlignment - 1);
	}
	return instanceSize;
}

Buffer::Buffer(Device& device,
	VkDeviceSize bufferSize,
	VkBufferUsageFlags usageFlags,
	VkMemoryPropertyFlags memoryPropertyFlags) :
	mDevice{ device },
	mBufferSize{ bufferSize },
	mUsageFlags{ usageFlags },
	mMemoryPropertyFlags{ memoryPropertyFlags } {
	device.createBuffer(mBufferSize, usageFlags, memoryPropertyFlags, mBuffer, mMemory);
}

Buffer::Buffer(Device& device,
	VkDeviceSize instanceSize,
	uint32_t instanceCount,
	VkBufferUsageFlags usageFlags,
	VkMemoryPropertyFlags memoryPropertyFlags,
	VkDeviceSize minOffsetAlignment) :
	mDevice{ device },
	mUsageFlags{ usageFlags },
	mMemoryPropertyFlags{ memoryPropertyFlags } {
	mAlignmentSize = getAlignment(instanceSize, minOffsetAlignment);
	mBufferSize = mAlignmentSize * instanceCount;
	device.createBuffer(mBufferSize, usageFlags, memoryPropertyFlags, mBuffer, mMemory);
}

Buffer::~Buffer() {
	unmap();
	vkDestroyBuffer(mDevice.device(), mBuffer, nullptr);
	vkFreeMemory(mDevice.device(), mMemory, nullptr);
}

VkResult Buffer::map() {
	assert(mBuffer && mMemory && "Called map on buffer before create");
	assert(mMemoryPropertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT && "Buffer can't be mapped");

	return vkMapMemory(mDevice.device(), mMemory, 0, mBufferSize, 0, &mMapped);
}

void Buffer::unmap() {
	if (mMapped) {
		vkUnmapMemory(mDevice.device(), mMemory);
		mMapped = nullptr;
	}
}

void Buffer::write(void* data, VkDeviceSize size, VkDeviceSize offset) {
	assert(mMapped && "Cannot copy to unmapped buffer");
	assert(mBufferSize >= (offset + size) && "Writing data larger than destunation buffer");

	void* dst = (uint8_t*)mMapped + offset;

	memcpy(dst, data, size);
}

void Buffer::writeByIndex(void* data, VkDeviceSize size, int index) {
	assert(size <= mAlignmentSize && "Writing data by index larger than alignment size");

	write(data, size, mAlignmentSize * index);
}

void Buffer::copyDataTo(Buffer& other) {
	assert(mBufferSize >= other.mBufferSize && "Copying data larger than destunation buffer");
	assert(mUsageFlags & VK_BUFFER_USAGE_TRANSFER_SRC_BIT && "Buffer can't be used as the source of copying");
	assert(other.mUsageFlags & VK_BUFFER_USAGE_TRANSFER_DST_BIT && "Buffer can't be used as the destination of copying");

	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandPool = mDevice.getCommandPool();
	allocInfo.commandBufferCount = 1;

	VkCommandBuffer commandBuffer;
	if (vkAllocateCommandBuffers(mDevice.device(), &allocInfo, &commandBuffer) != VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate command buffers!");
	}

	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	vkBeginCommandBuffer(commandBuffer, &beginInfo);

	VkBufferCopy copyRegion{};
	copyRegion.srcOffset = 0;
	copyRegion.dstOffset = 0;
	copyRegion.size = mBufferSize;
	vkCmdCopyBuffer(commandBuffer, mBuffer, other.mBuffer, 1, &copyRegion);

	vkEndCommandBuffer(commandBuffer);

	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = &commandBuffer;

	vkQueueSubmit(mDevice.getGraphicsQueue(), 1, &submitInfo, VK_NULL_HANDLE);
	vkQueueWaitIdle(mDevice.getGraphicsQueue());

	vkFreeCommandBuffers(mDevice.device(), mDevice.getCommandPool(), 1, &commandBuffer);
}

VkResult Buffer::flush(VkDeviceSize size, VkDeviceSize offset) {
	assert(mMapped && "Cannot flush unmapped buffer");
	assert(mBufferSize >= (offset + size) && "Flushing data larger than buffer");

	VkMappedMemoryRange mappedRange = {};
	mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
	mappedRange.memory = mMemory;
	mappedRange.offset = offset;
	mappedRange.size = size;
	
	return vkFlushMappedMemoryRanges(mDevice.device(), 1, &mappedRange);
}

VkResult Buffer::flushByIndex(VkDeviceSize size, int index) {
	assert(size <= mAlignmentSize && "Flushing data by index larger than alignment size");

	return flush(size, mAlignmentSize * index);
}

VkBuffer Buffer::getBuffer() const { 
	return mBuffer;
}

VkDescriptorBufferInfo Buffer::descriptorInfo() {
	return VkDescriptorBufferInfo{
		mBuffer,
		0,
		mBufferSize,
	};
}

///////////////////////////////////////

///**
// * Returns the minimum instance size required to be compatible with devices minOffsetAlignment
// *
// * @param instanceSize The size of an instance
// * @param minOffsetAlignment The minimum required alignment, in bytes, for the offset member (eg
// * minUniformBufferOffsetAlignment)
// *
// * @return VkResult of the buffer mapping call
// */
//VkDeviceSize LveBuffer::getAlignment(VkDeviceSize instanceSize, VkDeviceSize minOffsetAlignment) {
//	if (minOffsetAlignment > 0) {
//		return (instanceSize + minOffsetAlignment - 1) & ~(minOffsetAlignment - 1);
//	}
//	return instanceSize;
//}
//
//LveBuffer::LveBuffer(
//	LveDevice& device,
//	VkDeviceSize instanceSize,
//	uint32_t instanceCount,
//	VkBufferUsageFlags usageFlags,
//	VkMemoryPropertyFlags memoryPropertyFlags,
//	VkDeviceSize minOffsetAlignment)
//	: lveDevice{ device },
//	instanceSize{ instanceSize },
//	instanceCount{ instanceCount },
//	usageFlags{ usageFlags },
//	memoryPropertyFlags{ memoryPropertyFlags } {
//	alignmentSize = getAlignment(instanceSize, minOffsetAlignment);
//	bufferSize = alignmentSize * instanceCount;
//	device.createBuffer(bufferSize, usageFlags, memoryPropertyFlags, buffer, memory);
//}
//
//LveBuffer::~LveBuffer() {
//	unmap();
//	vkDestroyBuffer(lveDevice.device(), buffer, nullptr);
//	vkFreeMemory(lveDevice.device(), memory, nullptr);
//}
//
///**
// * Map a memory range of this buffer. If successful, mapped points to the specified buffer range.
// *
// * @param size (Optional) Size of the memory range to map. Pass VK_WHOLE_SIZE to map the complete
// * buffer range.
// * @param offset (Optional) Byte offset from beginning
// *
// * @return VkResult of the buffer mapping call
// */
//VkResult LveBuffer::map(VkDeviceSize size, VkDeviceSize offset) {
//	assert(buffer && memory && "Called map on buffer before create");
//	return vkMapMemory(lveDevice.device(), memory, offset, size, 0, &mapped);
//}
//
///**
// * Unmap a mapped memory range
// *
// * @note Does not return a result as vkUnmapMemory can't fail
// */
//void LveBuffer::unmap() {
//	if (mapped) {
//		vkUnmapMemory(lveDevice.device(), memory);
//		mapped = nullptr;
//	}
//}
//
///**
// * Copies the specified data to the mapped buffer. Default value writes whole buffer range
// *
// * @param data Pointer to the data to copy
// * @param size (Optional) Size of the data to copy. Pass VK_WHOLE_SIZE to flush the complete buffer
// * range.
// * @param offset (Optional) Byte offset from beginning of mapped region
// *
// */
//void LveBuffer::writeToBuffer(void* data, VkDeviceSize size, VkDeviceSize offset) {
//	assert(mapped && "Cannot copy to unmapped buffer");
//
//	if (size == VK_WHOLE_SIZE) {
//		memcpy(mapped, data, bufferSize);
//	}
//	else {
//		char* memOffset = (char*)mapped;
//		memOffset += offset;
//		memcpy(memOffset, data, size);
//	}
//}
//
///**
// * Flush a memory range of the buffer to make it visible to the device
// *
// * @note Only required for non-coherent memory
// *
// * @param size (Optional) Size of the memory range to flush. Pass VK_WHOLE_SIZE to flush the
// * complete buffer range.
// * @param offset (Optional) Byte offset from beginning
// *
// * @return VkResult of the flush call
// */
//VkResult LveBuffer::flush(VkDeviceSize size, VkDeviceSize offset) {
//	VkMappedMemoryRange mappedRange = {};
//	mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
//	mappedRange.memory = memory;
//	mappedRange.offset = offset;
//	mappedRange.size = size;
//	return vkFlushMappedMemoryRanges(lveDevice.device(), 1, &mappedRange);
//}
//
///**
// * Invalidate a memory range of the buffer to make it visible to the host
// *
// * @note Only required for non-coherent memory
// *
// * @param size (Optional) Size of the memory range to invalidate. Pass VK_WHOLE_SIZE to invalidate
// * the complete buffer range.
// * @param offset (Optional) Byte offset from beginning
// *
// * @return VkResult of the invalidate call
// */
//VkResult LveBuffer::invalidate(VkDeviceSize size, VkDeviceSize offset) {
//	VkMappedMemoryRange mappedRange = {};
//	mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
//	mappedRange.memory = memory;
//	mappedRange.offset = offset;
//	mappedRange.size = size;
//	return vkInvalidateMappedMemoryRanges(lveDevice.device(), 1, &mappedRange);
//}
//
///**
// * Create a buffer info descriptor
// *
// * @param size (Optional) Size of the memory range of the descriptor
// * @param offset (Optional) Byte offset from beginning
// *
// * @return VkDescriptorBufferInfo of specified offset and range
// */
//VkDescriptorBufferInfo LveBuffer::descriptorInfo(VkDeviceSize size, VkDeviceSize offset) {
//	return VkDescriptorBufferInfo{
//		buffer,
//		offset,
//		size,
//	};
//}
//
///**
// * Copies "instanceSize" bytes of data to the mapped buffer at an offset of index * alignmentSize
// *
// * @param data Pointer to the data to copy
// * @param index Used in offset calculation
// *
// */
//void LveBuffer::writeToIndex(void* data, int index) {
//	writeToBuffer(data, instanceSize, index * alignmentSize);
//}
//
///**
// *  Flush the memory range at index * alignmentSize of the buffer to make it visible to the device
// *
// * @param index Used in offset calculation
// *
// */
//VkResult LveBuffer::flushIndex(int index) { return flush(alignmentSize, index * alignmentSize); }
//
///**
// * Create a buffer info descriptor
// *
// * @param index Specifies the region given by index * alignmentSize
// *
// * @return VkDescriptorBufferInfo for instance at index
// */
//VkDescriptorBufferInfo LveBuffer::descriptorInfoForIndex(int index) {
//	return descriptorInfo(alignmentSize, index * alignmentSize);
//}
//
///**
// * Invalidate a memory range of the buffer to make it visible to the host
// *
// * @note Only required for non-coherent memory
// *
// * @param index Specifies the region to invalidate: index * alignmentSize
// *
// * @return VkResult of the invalidate call
// */
//VkResult LveBuffer::invalidateIndex(int index) {
//	return invalidate(alignmentSize, index * alignmentSize);
//}
