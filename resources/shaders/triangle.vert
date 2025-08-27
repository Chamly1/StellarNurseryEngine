#version 450

layout(location = 0) in vec2 inPosition;
layout(location = 1) in vec3 inColor;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform ModelMatrix {
	mat4 model;
	mat4 proj;
} modelMatrix;

void main() {
	vec3 resPos = (modelMatrix.proj * modelMatrix.model * vec4(inPosition, 0.0, 1.0)).xyz;
    gl_Position = vec4(resPos, 1.0);
    fragColor = inColor;
}
