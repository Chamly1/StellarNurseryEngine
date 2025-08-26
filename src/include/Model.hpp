#ifndef MODEL_HPP
#define MODEL_HPP

#include "Device.hpp"
#include "Buffer.hpp"

#include "glm/glm.hpp"

#include <memory>

// TODO: rename to Vertex2D?
struct Vertex {
	glm::vec2 position;
	glm::vec3 color;

	static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
	static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
};

class Model {
private:
	Device& mDevice;
	std::unique_ptr<Buffer> mVertexBuffer;
	uint32_t mVertexCount;

public:
	Model(Device& device, const std::vector<Vertex>& vertices);
	~Model();

	void bind(VkCommandBuffer commandBuffer);
	void draw(VkCommandBuffer commandBuffer);

	Model(const Model& other) = delete;
	Model& operator=(const Model& other) = delete;
	Model(Model&& other) = delete;
	Model& operator=(Model&& other) = delete;
};

#endif // MODEL_HPP
