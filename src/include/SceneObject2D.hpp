#ifndef SCENEOBJECT2D_HPP
#define SCENEOBJECT2D_HPP

#include "Model.hpp"

#include <glm/glm.hpp>

#include <memory>

struct Transform2D {
	glm::vec2 translation; // position (x, y)
	float rotation;        // radians
	glm::vec2 scale;       // scale factor (x, y)

	Transform2D();
	glm::mat4 calculateModelMatrix();
};

class SceneObject2D {
private:


public:
	std::shared_ptr<Model> model;
	glm::vec3 color;
	Transform2D transform;
	
	SceneObject2D() = default;
	SceneObject2D(SceneObject2D&& other) = default;
	SceneObject2D& operator=(SceneObject2D&& other) = default;

	SceneObject2D(const SceneObject2D& other) = delete;
	SceneObject2D& operator=(const SceneObject2D& other) = delete;
};

#endif // SCENEOBJECT2D_HPP
