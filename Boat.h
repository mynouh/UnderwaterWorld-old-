
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class Boat
{
private:
    GLuint VAO;
    GLuint VBO;

    GLsizei vertexCount;

    glm::vec3 position;

    void BuildGeometry();

public:
    explicit Boat(const glm::vec3& position);

    ~Boat();

    Boat(const Boat&) = delete;
    Boat& operator=(const Boat&) = delete;

    void Draw(Shader& shader, float time);

    void Shutdown();
};
