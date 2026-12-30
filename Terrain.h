#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include "Shader.h"

class Terrain
{
public:
    Terrain();

    void Draw(Shader& shader);
    float GetHeight(float x, float z);

private:
    GLuint VAO, VBO;
    GLuint rockVAO, rockVBO;

    int gridSize;
    float size;

    std::vector<float> vertices;
    std::vector<float> rockVertices;

    void generateTerrain();
    void generateRocks();

    void drawPart(
        Shader& shader,
        glm::mat4 model,
        glm::vec3 color
    );
};