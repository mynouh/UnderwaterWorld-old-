#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

#include "Shader.h"

class Water
{
public:
    Water();

    void Draw(
        Shader& shader,
        float time
    );

private:
    GLuint VAO;
    GLuint VBO;

    int gridSize;
    float size;

    std::vector<float> vertices;

    void generate();
};