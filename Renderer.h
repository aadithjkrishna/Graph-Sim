#ifndef RENDERER_H
#define RENDERER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <filesystem>
#include <chrono>

#include "Shader.h"
#include "VBO.h"
#include "VAO.h"
#include "Camera.h"
#include "Graph.h"

struct MouseState {
	double xpos = 0, ypos = 0;
	int button = 0;
	int action = 0;
	int mods = 0;
};

struct KeyState {
	int key;
	int scancode;
	int action;
	int mods;

	bool isPressed() const { return action == GLFW_PRESS; }
	bool isReleased() const { return action == GLFW_RELEASE; }
};

class Renderer {
public:
	Renderer(int width, int height, std::string title);
	unsigned int width;
	unsigned int height;

	const unsigned int TEXTURE_WIDTH = 3840, TEXTURE_HEIGHT = 2160;

	Shader* shader = nullptr;
	Shader* computeShader = nullptr;

	unsigned int texture = 0;

	double deltaTime = 0.0f;

	VAO* vao;

	bool enableSecondWindow = false;

	bool wireFrame;

	std::string title;
	GLFWwindow* window = nullptr;
	GLFWwindow* window2 = nullptr;
	MouseState mouse;
	void Init();
	void Run();
	void Destroy();
	static void mousePositionCallback(GLFWwindow* window, double xpos, double ypos);
	static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

	void onMouseMove(double xpos, double ypos);
	void onMouseButton(int button, int action, int mods);

	static void keyPressCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

	void onKeyPress(const KeyState& keyState);
};

#endif