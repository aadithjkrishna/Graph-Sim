#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include<glm/gtx/vector_angle.hpp>
#include<glm/gtx/rotate_vector.hpp>

#include "Shader.h"

class Camera {
public:
	glm::vec3 Position;
	glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, 1.0f);
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::mat4 cameraMatrix = glm::mat4(1.0f);

	unsigned int width, height;

	bool firstClick = true;

	float speed = 2.0f;
	float sensitivity = 100.0f;

	Camera(unsigned int width, unsigned int height, glm::vec3 position) : width(width), height(height), Position(position) {}

	void updateMatrix(float FOVdeg, float nearPlane, float farPlane);
	void Matrix(Shader& shader, const char* uniform);
	void input(GLFWwindow* window, double deltaTime);
};