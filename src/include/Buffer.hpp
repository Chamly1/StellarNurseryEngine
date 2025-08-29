#ifndef BUFFER_HPP
#define BUFFER_HPP

#include "Device.hpp"

class Buffer {
private:
	Device& mDevice;
	void* mMapped = nullptr;
	VkBuffer mBuffer = VK_NULL_HANDLE;
	VkDeviceMemory mMemory = VK_NULL_HANDLE;

	VkDeviceSize mBufferSize;
	VkDeviceSize mAlignmentSize;
	VkBufferUsageFlags mUsageFlags;
	VkMemoryPropertyFlags mMemoryPropertyFlags;

	VkDeviceSize getAlignment(VkDeviceSize instanceSize, VkDeviceSize minOffsetAlignment);

public:
	Buffer(Device& device,
		VkDeviceSize bufferSize,
		VkBufferUsageFlags usageFlags,
		VkMemoryPropertyFlags memoryPropertyFlags);
	// be aware of device.limits.properties.minUniformBufferOffsetAlignment
	// TODO: add to asserts?
	Buffer(Device& device,
		VkDeviceSize instanceSize,
		uint32_t instanceCount,
		VkBufferUsageFlags usageFlags,
		VkMemoryPropertyFlags memoryPropertyFlags,
		VkDeviceSize minOffsetAlignment);
	~Buffer();

	VkResult map();
	void unmap();

	void write(void* data, VkDeviceSize size, VkDeviceSize offset = 0);
	void writeByIndex(void* data, VkDeviceSize size, int index);
	void copyDataTo(Buffer& other);

	// be aware of device.limits.properties.NonCoherentAtomSize
	// TODO: add to asserts?
	VkResult flush(VkDeviceSize size, VkDeviceSize offset = 0);
	VkResult flushByIndex(VkDeviceSize size, int index);

	VkBuffer getBuffer() const;

	VkDescriptorBufferInfo descriptorInfo();

	Buffer(const Buffer& other) = delete;
	Buffer& operator=(const Buffer& other) = delete;
	Buffer(Buffer&& other) = delete;
	Buffer& operator=(Buffer&& other) = delete;
};

///////////////////////////////////////

//class LveBuffer {
//public:
//	LveBuffer(
//		LveDevice& device,
//		VkDeviceSize instanceSize,
//		uint32_t instanceCount,
//		VkBufferUsageFlags usageFlags,
//		VkMemoryPropertyFlags memoryPropertyFlags,
//		VkDeviceSize minOffsetAlignment = 1);
//	~LveBuffer();
//
//	LveBuffer(const LveBuffer&) = delete;
//	LveBuffer& operator=(const LveBuffer&) = delete;
//
//	VkResult map(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
//	void unmap();
//
//	void writeToBuffer(void* data, VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
//	VkResult flush(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
//	VkDescriptorBufferInfo descriptorInfo(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
//	VkResult invalidate(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
//
//	void writeToIndex(void* data, int index);
//	VkResult flushIndex(int index);
//	VkDescriptorBufferInfo descriptorInfoForIndex(int index);
//	VkResult invalidateIndex(int index);
//
//	VkBuffer getBuffer() const { return buffer; }
//	void* getMappedMemory() const { return mapped; }
//	uint32_t getInstanceCount() const { return instanceCount; }
//	VkDeviceSize getInstanceSize() const { return instanceSize; }
//	VkDeviceSize getAlignmentSize() const { return instanceSize; }
//	VkBufferUsageFlags getUsageFlags() const { return usageFlags; }
//	VkMemoryPropertyFlags getMemoryPropertyFlags() const { return memoryPropertyFlags; }
//	VkDeviceSize getBufferSize() const { return bufferSize; }
//
//private:
//	static VkDeviceSize getAlignment(VkDeviceSize instanceSize, VkDeviceSize minOffsetAlignment);
//
//	LveDevice& lveDevice;
//	void* mapped = nullptr;
//	VkBuffer buffer = VK_NULL_HANDLE;
//	VkDeviceMemory memory = VK_NULL_HANDLE;
//
//	VkDeviceSize bufferSize;
//	uint32_t instanceCount;
//	VkDeviceSize instanceSize;
//	VkDeviceSize alignmentSize;
//	VkBufferUsageFlags usageFlags;
//	VkMemoryPropertyFlags memoryPropertyFlags;
//};

#endif // BUFFER_HPP
