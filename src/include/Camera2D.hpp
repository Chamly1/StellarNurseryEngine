#ifndef CAMERA2D_HPP
#define CAMERA2D_HPP

#include "glm/glm.hpp"

class Camera2D {
private:
	glm::mat4 mProjectionMatrix{ 1.0 };

public:
	Camera2D(int windowWidth, int  windowHeight);

	void setWindowSize(int width, int height);

	const glm::mat4& getProjectionMatrix() const;

	Camera2D(const Camera2D& other) = delete;
	Camera2D& operator=(const Camera2D& other) = delete;
	Camera2D(Camera2D&& other) = delete;
	Camera2D& operator=(Camera2D&& other) = delete;
};

#endif // CAMERA2D_HPP
