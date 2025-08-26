#include "Model.hpp"

#include <stdexcept>

std::vector<VkVertexInputBindingDescription> Vertex::getBindingDescriptions() {
	std::vector<VkVertexInputBindingDescription> bindingDescription(1);
	bindingDescription[0].binding = 0;
	bindingDescription[0].stride = sizeof(Vertex);
	bindingDescription[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

	return bindingDescription;
}

std::vector<VkVertexInputAttributeDescription> Vertex::getAttributeDescriptions() {
	std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
	attributeDescriptions[0].binding = 0;
	attributeDescriptions[0].location = 0;
	attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
	attributeDescriptions[0].offset = offsetof(Vertex, position);

	attributeDescriptions[1].binding = 0;
	attributeDescriptions[1].location = 1;
	attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
	attributeDescriptions[1].offset = offsetof(Vertex, color);

	return attributeDescriptions;
}

// TODO: Create a custom allocator that splits up a single allocation among
// many different objects by using the offset parameters or use the
// VulkanMemoryAllocator library provided by the GPUOpen initiative.
// That needed becuse the maximum number of simultaneous memory allocations
// is limited by the maxMemoryAllocationCount physical device limit
Model::Model(Device& device, const std::vector<Vertex>& vertices) : mDevice{device} {
	mVertexCount = static_cast<uint32_t>(vertices.size());
	VkDeviceSize bufferSize = sizeof(vertices[0]) * mVertexCount;

	Buffer stagingBuffer{
		mDevice,
		bufferSize,
		VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
		VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
	};

	stagingBuffer.map();
	stagingBuffer.writeToBuffer((void*)vertices.data(), bufferSize);
	stagingBuffer.unmap();

	mVertexBuffer = std::make_unique<Buffer>(
		mDevice,
		bufferSize,
		VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
		VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

	// copy data from host-visible (CPU-accessible) memory (RAM for dedicated
	// GPUs) to device-local memory (VRAM for dedicated GPUs)
	stagingBuffer.copyDataTo(*mVertexBuffer);
}

Model::~Model() {

}

void Model::bind(VkCommandBuffer commandBuffer) {
	VkBuffer buffers[] = { mVertexBuffer->getBuffer()};
	VkDeviceSize offsets[] = { 0 };
	vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);
}

void Model::draw(VkCommandBuffer commandBuffer) {
	vkCmdDraw(commandBuffer, mVertexCount, 1, 0, 0);
}
