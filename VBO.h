#pragma once

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

struct Vertex_Pos {
    glm::vec3 position;
};
struct Vertex_PosColor {
    glm::vec3 position;
    glm::vec3 color;
};
struct Vertex_PosTex {
    glm::vec3 position;
    glm::vec2 texCoord;
};
struct Vertex_PosNormal {
    glm::vec3 position;
    glm::vec3 normal;
};
struct Vertex_PosNormalTex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};
struct Vertex_PosColorTex {
    glm::vec3 position;
    glm::vec3 color;
    glm::vec2 texCoord;
};
struct Vertex_Full {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 tangent;
    glm::vec3 bitangent;
    glm::vec2 texCoord;
    glm::vec3 color;
};

class VBO
{
public:
	GLuint ID;
    template <typename T>
    VBO(const std::vector<T>& vertices) {
        glGenBuffers(1, &ID);
        glBindBuffer(GL_ARRAY_BUFFER, ID);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(T), vertices.data(), GL_STATIC_DRAW);
    };
	void Bind();
	void Unbind();
	void Delete();
};