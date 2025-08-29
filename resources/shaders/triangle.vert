#version 450

layout(location = 0) in vec2 inPosition;
layout(location = 1) in vec3 inColor;

layout(location = 0) out vec3 fragColor;

layout(set = 0, binding = 0) uniform Ubo2D {
	mat4 proj;
} ubo2D;

layout(push_constant) uniform ModelMatrix {
	mat4 model;
} modelMatrix;

void main() {
	vec3 resPos = (ubo2D.proj * modelMatrix.model * vec4(inPosition, 0.0, 1.0)).xyz;
    gl_Position = vec4(resPos, 1.0);
    fragColor = inColor;
}
