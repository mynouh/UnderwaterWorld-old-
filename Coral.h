
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

#include <vector>

class Coral
{
private:
    struct DrawBatch
    {
        unsigned int indexOffset;
        unsigned int indexCount;
        glm::vec3 color;
        float phase;
    };

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<DrawBatch> batches;

    void AddBranch(
        glm::vec3 start,
        glm::vec3 end,
        float radius,
        glm::vec3 color
    );

    void AddSphere(
        glm::vec3 center,
        float radius,
        glm::vec3 color
    );

    void BuildGeometry();

public:
    Coral();
    ~Coral();

    Coral(const Coral&) = delete;
    Coral& operator=(const Coral&) = delete;

    void Shutdown();

    void Draw(
        class Shader& shader,
        const glm::vec3& position,
        float scale = 1.0f,
        float time = 0.0f
    );
};
