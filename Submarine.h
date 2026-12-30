#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class Submarine
{
private:
    GLuint VAO;
    GLuint VBO;

    GLsizei vertexCount;

    glm::vec3 position;

    void BuildGeometry();

public:
    explicit Submarine(const glm::vec3& position);

    ~Submarine();

    Submarine(const Submarine&) = delete;
    Submarine& operator=(const Submarine&) = delete;

    void Draw(Shader& shader, float time);

    void Shutdown();
};