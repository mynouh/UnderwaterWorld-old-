
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

class Shader;

class WaterPark
{
private:

    struct DrawBatch
    {
        unsigned int indexOffset;
        unsigned int indexCount;
        glm::vec3 color;
    };

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<DrawBatch> batches;

    void BuildGeometry();

    void AddBox(
        glm::vec3 center,
        glm::vec3 size,
        glm::vec3 color
    );

    void AddCylinder(
        glm::vec3 start,
        glm::vec3 end,
        float radius,
        glm::vec3 color
    );

public:

    WaterPark();
    ~WaterPark();

    WaterPark(const WaterPark&) = delete;
    WaterPark& operator=(const WaterPark&) = delete;

    void Draw(
        Shader& shader,
        const glm::vec3& position,
        float time
    );

    void Shutdown();
};
