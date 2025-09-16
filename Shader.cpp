#include "Shader.h"

static std::string getProjectDirectory() {
	std::filesystem::path projectDir = std::filesystem::current_path();
	return projectDir.string();
}

static std::string readFile(const char* filename) {
	std::ifstream in(filename, std::ios::binary);
	if (in) {
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();

		// Strip UTF-8 BOM if present
		if (contents.size() >= 3 &&
			static_cast<unsigned char>(contents[0]) == 0xEF &&
			static_cast<unsigned char>(contents[1]) == 0xBB &&
			static_cast<unsigned char>(contents[2]) == 0xBF) {
			contents = contents.substr(3);
		}

		return contents;
	}
	char errorBuffer[256];
	strerror_s(errorBuffer, sizeof(errorBuffer), errno);
	throw std::ios_base::failure("Error opening file: " + std::string(filename) + " - " + std::string(errorBuffer));
}


void Shader::compileProgram() {
	std::string vertexSource = readFile(vertexPath.c_str());
	const char* vertexCode = vertexSource.c_str();
	std::string fragmentSource = readFile(fragmentPath.c_str());
	const char* fragmentCode = fragmentSource.c_str();

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexCode, NULL);
	glCompileShader(vertexShader);
	compileErrors(vertexShader, "VERTEX");

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentCode, NULL);
	glCompileShader(fragmentShader);
	compileErrors(fragmentShader, "FRAGMENT");

	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glLinkProgram(ID);
	compileErrors(ID, "PROGRAM");

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void Shader::compileProgram(bool isComputeShader) {
	std::string computeSource = readFile(computePath.c_str());
	const char* computeCode = computeSource.c_str();

	GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);
	glShaderSource(computeShader, 1, &computeCode, NULL);
	glCompileShader(computeShader);
	compileErrors(computeShader, "COMPUTE");
	
	ID = glCreateProgram();
	glAttachShader(ID, computeShader);
	glLinkProgram(ID);
	compileErrors(ID, "PROGRAM");

	glDeleteShader(computeShader);
}

void Shader::use() {
	glUseProgram(ID);
}

Shader::Shader(const char* vertex, const char* fragment) {
	vertexPath = getProjectDirectory() + "/resources/shaders/" + vertex;
	fragmentPath = getProjectDirectory() + "/resources/shaders/" + fragment;

	compileProgram();
}

Shader::Shader(const char* compute) {
	computePath = getProjectDirectory() + "/resources/shaders/" + compute;

	compileProgram(true);
}

void Shader::compileErrors(unsigned int shader, const char* type)
{
	// Stores the status of compilation
	GLint hasCompiled;
	// Character array to store error message in
	char infoLog[1024];

	if (std::strcmp(type, "PROGRAM") != 0)
	{
		glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
		if (hasCompiled == GL_FALSE)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "SHADER_COMPILATION_ERROR for:" << type << "\n" << infoLog << std::endl;
		}
	}
	else
	{
		glGetProgramiv(shader, GL_LINK_STATUS, &hasCompiled);
		if (hasCompiled == GL_FALSE)
		{
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "SHADER_LINKING_ERROR for:" << type << "\n" << infoLog << std::endl;
		}
	}
}

void Shader::setInt(const GLchar* name, int val) const {
	glUniform1i(glGetUniformLocation(ID, name), val);
}

void Shader::setFloat(const GLchar* name, float val) const {
	glUniform1f(glGetUniformLocation(ID, name), val);
}

void Shader::setVec2(const GLchar* name, glm::vec2 val) const {
	glUniform2f(glGetUniformLocation(ID, name), val.x, val.y);
}

void Shader::setVec3(const GLchar* name, glm::vec3 val) const {
	glUniform3f(glGetUniformLocation(ID, name), val.x, val.y, val.z);
}

void Shader::setMat4(const GLchar* name, glm::mat4 val) const {
	glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, glm::value_ptr(val));
}

void Shader::refresh() {
	compileProgram();
}

void Shader::refresh(bool val) {
	compileProgram(true);
}

void Shader::Delete()
{
	glDeleteProgram(ID);
}