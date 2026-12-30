#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class HarborWater
{
private:
    GLuint VAO, VBO;

    glm::vec3 position;
    float width, depth;

    void BuildGeometry();

public:
    HarborWater(const glm::vec3& position, float width, float depth);
    ~HarborWater();

    HarborWater(const HarborWater&) = delete;
    HarborWater& operator=(const HarborWater&) = delete;

    void Draw(Shader& shader, float time, GLuint reflectionTexture);

    void Shutdown();
};