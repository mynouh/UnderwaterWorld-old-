
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

class Shader;

class RocketPlatform
{
private:
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    glm::vec3 position;

    void BuildGeometry();

public:
    explicit RocketPlatform(
        const glm::vec3& position
    );

    ~RocketPlatform();

    RocketPlatform(const RocketPlatform&) = delete;
    RocketPlatform& operator=(const RocketPlatform&) = delete;

    void Draw(
        Shader& shader,
        float time
    );

    void Shutdown();
};
