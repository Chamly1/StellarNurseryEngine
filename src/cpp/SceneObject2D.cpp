#include "SceneObject2D.hpp"

Transform2D::Transform2D() : translation(0.f, 0.f), rotation(0.f), scale(1.f, 1.f) {

}

// TODO: optimize
glm::mat4 Transform2D::calculateModelMatrix() {
	// translation matrix
	glm::mat3 translationMatrix = glm::mat3(1.f);
	translationMatrix[0][2] = translation.x;
	translationMatrix[1][2] = translation.y;

	// rotation matrix
	float cos = glm::cos(rotation);
	float sin = glm::sin(rotation);
	glm::mat3 rotationMatrix = glm::mat3(1.f);
	rotationMatrix[0][0] = cos;
	rotationMatrix[0][1] = -sin;
	rotationMatrix[1][0] = sin;
	rotationMatrix[1][1] = cos;

	// scale matrix
	glm::mat3 scaleMatrix = glm::mat3(1.f);
	scaleMatrix[0][0] = scale.x;
	scaleMatrix[1][1] = scale.y;

	return glm::mat4(translationMatrix * rotationMatrix * scaleMatrix);
}
