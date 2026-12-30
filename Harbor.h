
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class Harbor
{
private:
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    GLsizei indexCount;

    glm::vec3 position;

    void BuildGeometry();

public:
    explicit Harbor(const glm::vec3& position);

    ~Harbor();

    Harbor(const Harbor&) = delete;
    Harbor& operator=(const Harbor&) = delete;

    void Draw(Shader& shader);

    void Shutdown();
};
