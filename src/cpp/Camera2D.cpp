#include "Camera2D.hpp"

#include "glm/gtc/matrix_transform.hpp"

Camera2D::Camera2D(int windowWidth, int  windowHeight) {
	setWindowSize(windowWidth, windowHeight);
}

void Camera2D::setWindowSize(int width, int height) {
	mProjectionMatrix = glm::ortho(0.f, static_cast<float>(width), static_cast<float>(height), 0.f, -1.f, 1.f);
}

const glm::mat4& Camera2D::getProjectionMatrix() const {
	return mProjectionMatrix;
}
