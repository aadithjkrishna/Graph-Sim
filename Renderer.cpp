#include "Renderer.h"

// Returns a random integer in the range [min, max] (inclusive)
int randomBetween(int min, int max) {
    if (min > max) std::swap(min, max);
    return min + rand() % (max - min + 1);
}

// Returns a random float in the range [min, max)
float randomBetween(float min, float max) {
    if (min > max) std::swap(min, max);
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX) / (max - min));
}

void printVec3(glm::vec3& value) {
	std::cout << "Vec:  x:  " << value.x << " y:  " << value.y << " z:  " << value.z << '\n';
}

static void windowSizeCallback(GLFWwindow* window, int width, int height) {
	std::cout << "Width: " << width << " Height: " << height << '\n';
	Renderer* instance = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
	if (instance) {
		instance->width = width;
		instance->height = height;
		glViewport(0, 0, width, height);
	}
}

void Renderer::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	Renderer* instance = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
	if (instance) {
		instance->onMouseButton(button, action, mods);
	}
}

void Renderer::onMouseButton(int button, int action, int mods) {
	mouse.button = button;
	mouse.action = action;
	static bool flag = false;
	if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS && !flag) {
		shader->refresh();
		computeShader->refresh(true);
		std::cout << "Work" << '\n';
		flag = true;
	}
	else if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_RELEASE)
		flag = false;
}

void Renderer::mousePositionCallback(GLFWwindow* window, double xpos, double ypos) {
	Renderer* instance = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
	if (instance) {
		instance->onMouseMove(xpos, ypos);
	}
}

void Renderer::onMouseMove(double xpos, double ypos) {
	mouse.xpos = xpos;
	mouse.ypos = ypos;
	if (mouse.button == GLFW_MOUSE_BUTTON_LEFT && mouse.action == GLFW_PRESS) {
		//std::cout << "Xpos: " << xpos << " Ypos: " << ypos << '\n';
	}
}

void Renderer::keyPressCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	//std::cout << key << "," << scancode << "," << action << "," << mods << '\n';
	Renderer* instance = static_cast<Renderer*>(glfwGetWindowUserPointer(window));
	if (instance) {
		instance->onKeyPress( { key, scancode, action, mods } );
	}
}

void Renderer::onKeyPress(const KeyState& keyState) {
	if (keyState.key == GLFW_KEY_U && keyState.action == GLFW_PRESS)
		wireFrame = !wireFrame;
}

Renderer::Renderer(int widthVal, int heightVal, std::string titleStr) : width(widthVal), height(heightVal), title(titleStr), window(nullptr), vao(nullptr), wireFrame(false) {}

void Renderer::Init() {
	if (!glfwInit()) {
		std::cerr << "GLFW Initialization Failed!\n";
		exit(EXIT_FAILURE);
	}

	window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
	if (!window) {
		std::cerr << "Window Creation Failed!\n";
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	glfwSetWindowUserPointer(window, this);
	glfwSetWindowSizeCallback(window, windowSizeCallback);
	glfwSetMouseButtonCallback(window, mouseButtonCallback);
	glfwSetCursorPosCallback(window, mousePositionCallback);
	glfwSetKeyCallback(window, keyPressCallback);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 6);
	glfwSwapInterval(0);

	 if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
	     std::cerr << "Failed to initialize GLAD\n";
	     exit(EXIT_FAILURE);
	 }

	 float start_x = -1.0f, end_x = 1.0f;
	 float start_y = -1.0f, end_y = 1.0f;

	 std::vector<Vertex_PosColorTex> vertices_ = {
		{{ start_x, start_y, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
		{{ end_x, start_y, 0.0f}, {1.0f, 0.0f, 0.0f}, { 1.0f, 0.0f }},
		{{ start_x,  end_y, 0.0f}, {1.0f, 0.0f, 0.0f}, { 0.0f, 1.0f }},
		{{ end_x, end_y, 0.0f}, {1.0f, 0.0f, 0.0f}, { 1.0f, 1.0f }},
		{{ end_x, start_y, 0.0f}, {1.0f, 0.0f, 0.0f}, { 1.0f, 0.0f }},
		{{ start_x,  end_y, 0.0f}, {1.0f, 0.0f, 0.0f}, { 0.0f, 1.0f }},
	 };

	 shader = new Shader("default.vert", "default.frag");
	 computeShader = new Shader("Graph.comp");
	 shader->use();
	 computeShader->use();

	 vao = new VAO();

	 VBO vbo(vertices_);
	 vao->LinkAttrib(vbo, 0, 3, GL_FLOAT, 8 * sizeof(float), (void*) 0);
	 vao->LinkAttrib(vbo, 1, 3, GL_FLOAT, 8 * sizeof(float), (void*) (3 * sizeof(float)));
	 vao->LinkAttrib(vbo, 2, 2, GL_FLOAT, 8 * sizeof(float), (void*) (6 * sizeof(float)));

	 if (enableSecondWindow) {
		 window2 = glfwCreateWindow(400, 400, "SECOND", NULL, window);
		 if (!window2) {
			 std::cerr << "Window 2 not created!\n";
			 glfwTerminate();
			 exit(EXIT_FAILURE);
		 }
		 glfwMakeContextCurrent(window2);
		 vao->LinkAttrib(vbo, 0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0);
	 }

	 glGenTextures(1, &texture);
	 glActiveTexture(GL_TEXTURE0);
	 glBindTexture(GL_TEXTURE_2D, texture);
	 glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	 glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	 glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	 glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	 glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, TEXTURE_WIDTH, TEXTURE_HEIGHT, 0, GL_RGBA,GL_FLOAT, NULL);
	 glBindImageTexture(0, texture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA32F);
}

void Renderer::Run() {
	double lastFrame = 0.0;
	double currentFrame = 0.0;
	double fpsTimer = 0.0;

	std::vector<GPUEdges> edges;

	Graph graph;

	graph.addNode({ 0, 0 });
	//graph.addNode({ 2, 4 });
	//graph.addNode({ 5, 1 });
	//graph.addNode({ 5, 3 });
	//graph.addNode({ 6, -4 });
	//graph.addNode({ 1, 1 });
	//graph.addEdge(0, 1);
	//graph.addEdge(0, 4);
	//graph.addEdge(1, 2, true);
	//graph.addEdge(2, 4);
	//graph.addEdge(4, 6);
	//graph.addEdge(2, 5);

	graph.printGraph();

	for (int i = 0; i < graph.nodes.size(); i++) {
		for (int j = 0; j < graph.nodes[i].neighbors.size(); j++) {
			edges.push_back({ {i, graph.nodes[i].neighbors[j]} });
		}
	}

	bool pointsDirty = true;
	bool edgesDirty = true;

	GLuint ssbo, ssbo2;
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(GPUPoints) * graph.points.size(), graph.points.data(), GL_DYNAMIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, ssbo);

	glGenBuffers(1, &ssbo2);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo2);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(GPUEdges) * edges.size(), edges.data(), GL_DYNAMIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, ssbo2);

	pointsDirty = false;
	edgesDirty = false;

	static bool prevLeftClick = false;
	static bool prevRightClick = false;
	float spacing = 60.0f;

	while (!glfwWindowShouldClose(window) && (!enableSecondWindow || (window2 && !glfwWindowShouldClose(window2)))) {
		currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		fpsTimer += deltaTime;
		if (fpsTimer >= 0.5) {
			std::cout << "FPS: " << 1 / deltaTime << '\n';
			fpsTimer = 0.0;
		}

		glfwMakeContextCurrent(window);
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		static bool render = true;
		static bool clearCanvas = true;
		static bool leftButton = false;

		bool currentLeftClick = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
		bool leftClickPressed = currentLeftClick && !prevLeftClick;
		prevLeftClick = currentLeftClick;

		bool currentRightClick = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
		bool rightClickPressed = currentRightClick && !prevRightClick;
		prevRightClick = currentRightClick;

		if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
			clearCanvas = true;
		}
		if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
			render = !render;
		}
		static int T_Pressed = false;
		if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS && !T_Pressed) {
			graph.BFS();
			pointsDirty = true;
			T_Pressed = true;
		}
		if (glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE) {
			T_Pressed = false;
		}

		leftButton = currentLeftClick;

		glm::vec2 mouse_graph_pos = {
			(mouse.xpos / width * 2 - 1) * width / spacing,
			((height - mouse.ypos) / height * 2 - 1) * height / spacing
		};

		int mouse_graph_x = static_cast<int>(std::round(mouse_graph_pos.x));
		int mouse_graph_y = static_cast<int>(std::round(mouse_graph_pos.y));

		static int last_index = 0;
		static int curr_index = 0;

		if (leftClickPressed) {
			pointsDirty = true;
			edgesDirty = true;
			int index = graph.isNode({ mouse_graph_x, mouse_graph_y });
			
			if (index == -1) {
				//points.push_back({ {mouse_graph_x, mouse_graph_y}, Colors::BLACK });
				//points.push_back({ .coords = {mouse_graph_x, mouse_graph_y, 0, 0}, .color = {Colors::WHITE} });
				graph.addNode({ mouse_graph_x, mouse_graph_y });
				curr_index = graph.points.size() - 1;
			}
			else {
				curr_index = index;
			}
			if (last_index != curr_index && last_index >= 0 && curr_index >= 0) {
				edges.push_back({ {last_index, curr_index} });
				graph.addEdge(last_index, curr_index);
			}
			last_index = curr_index;
			//graph.BFS();
		}

		//static int lastSelectedNode = -1;

		//if (leftClickPressed) {
		//	glm::vec2 gridCoord = glm::vec2(
		//		static_cast<int>(mouse.xpos / spacing * 2),
		//		static_cast<int>((height - mouse.ypos) / spacing * 2)
		//	);

		//	glm::vec2 res = glm::vec2(TEXTURE_WIDTH / (spacing * 2), TEXTURE_HEIGHT / (spacing * 2));
		//	gridCoord -= res;

		//	glm::vec4 color = Colors::WHITE;
		//	int index = graph.isNode(gridCoord);

		//	if (index == -1) {
		//		points.push_back({ gridCoord, 0, 0, color });
		//		graph.addNode(gridCoord);
		//		pointsDirty = true;
		//		edgesDirty = true;

		//		std::cout << "Added point at grid: " << gridCoord.x << ", " << gridCoord.y << '\n';

		//		// Connect to previous node if any
		//		if (lastSelectedNode != -1) {
		//			edges.push_back({ {lastSelectedNode, (int)points.size() - 1} });
		//			graph.addEdge(lastSelectedNode, (int)points.size() - 1);
		//			edgesDirty = true;
		//		}

		//		lastSelectedNode = (int)points.size() - 1; // update last selected
		//	}
		//	else {
		//		std::cout << "Point exists\n";
		//		lastSelectedNode = index; // select existing node
		//	}
		//}


		// Update SSBOs only when dirty
		if (pointsDirty) {
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
			glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(GPUPoints) * graph.points.size(), nullptr, GL_DYNAMIC_DRAW); // Resize
			glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(GPUPoints) * graph.points.size(), graph.points.data());
			pointsDirty = false;
		}

		if (edgesDirty) {
			glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo2);
			glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(GPUEdges) * edges.size(), nullptr, GL_DYNAMIC_DRAW); // Resize
			glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(GPUEdges) * edges.size(), edges.data());
			edgesDirty = false;
		}

		if (render) {
			computeShader->use();
			glm::vec2 pos = glm::vec2(mouse.xpos, height - mouse.ypos) / glm::vec2(width, height);
			computeShader->setVec2("pos", pos);
			computeShader->setFloat("t", currentFrame);
			computeShader->setInt("clearCanvas", clearCanvas);
			computeShader->setInt("leftButton", leftButton);

			clearCanvas = false;

			glDispatchCompute(TEXTURE_WIDTH / 16, TEXTURE_HEIGHT / 16, 1);
			glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
		}

		glActiveTexture(GL_TEXTURE0);
		shader->use();
		vao->Bind();
		glDrawArrays(GL_TRIANGLES, 0, 6);
		glfwSwapBuffers(window);

		static bool prevWireFrame = false;
		if (prevWireFrame != wireFrame) {
			glPolygonMode(GL_FRONT_AND_BACK, wireFrame ? GL_LINE : GL_FILL);
			prevWireFrame = wireFrame;
		}

		if (enableSecondWindow) {
			glfwMakeContextCurrent(window2);
			glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			shader->use();
			vao->Bind();
			glDrawArrays(GL_TRIANGLES, 0, 6);
			glfwSwapBuffers(window2);
		}

		glfwPollEvents();
	}

	// Cleanup SSBOs
	glDeleteBuffers(1, &ssbo);
	glDeleteBuffers(1, &ssbo2);
}


void Renderer::Destroy() {
	if (window) {
		glfwDestroyWindow(window);
		window = nullptr;
	}
	if (window2) {
		glfwDestroyWindow(window2);
		window2 = nullptr;
	}

	shader->Delete();
	glfwTerminate();
}