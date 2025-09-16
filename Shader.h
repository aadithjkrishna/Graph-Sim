#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader {
public:
	GLuint ID;
	void use();
	Shader(const char* vertex, const char* fragment);
	Shader(const char* compute);
	void compileErrors(unsigned int shader, const char* type);
	void compileProgram();
	void compileProgram(bool isComputeShader);
	void Delete();
	void refresh();
	void refresh(bool val);
	std::string vertexPath, fragmentPath, computePath;

	void setInt(const GLchar* name, int val) const;
	void setFloat(const GLchar* name, float val) const;
	void setVec2(const GLchar* name, glm::vec2 val) const;
	void setVec3(const GLchar* name, glm::vec3 val) const;
	void setMat4(const GLchar* name, glm::mat4 val) const;
};

#endif