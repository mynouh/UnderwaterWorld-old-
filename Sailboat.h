#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class Sailboat
{
private:
    GLuint VAO;
    GLuint VBO;

    GLsizei vertexCount;

    glm::vec3 position;

    void BuildGeometry();

public:
    explicit Sailboat(const glm::vec3& position);

    ~Sailboat();

    Sailboat(const Sailboat&) = delete;
    Sailboat& operator=(const Sailboat&) = delete;

    void Draw(Shader& shader, float time);

    void Shutdown();
};