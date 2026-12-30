
#include "Boat.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>

Boat::Boat(const glm::vec3& position)
    : VAO(0),
    VBO(0),
    vertexCount(0),
    position(position)
{
    BuildGeometry();
}

Boat::~Boat()
{
    Shutdown();
}

void Boat::BuildGeometry()
{
    std::vector<float> vertices;

    auto AddTriangle = [&](glm::vec3 a, glm::vec3 b,
        glm::vec3 c, glm::vec3 color)
    {
        glm::vec3 normal =
            glm::normalize(glm::cross(b - a, c - a));

        for (const glm::vec3& p : { a, b, c })
        {
            vertices.insert(vertices.end(),
                {
                    p.x, p.y, p.z,
                    normal.x, normal.y, normal.z,
                    color.r, color.g, color.b
                });
        }
    };

    auto AddBox = [&](glm::vec3 center,
        glm::vec3 size,
        glm::vec3 color)
    {
        glm::vec3 h = size * 0.5f;

        glm::vec3 p000 = center + glm::vec3(-h.x, -h.y, -h.z);
        glm::vec3 p001 = center + glm::vec3(-h.x, -h.y, h.z);
        glm::vec3 p010 = center + glm::vec3(-h.x, h.y, -h.z);
        glm::vec3 p011 = center + glm::vec3(-h.x, h.y, h.z);

        glm::vec3 p100 = center + glm::vec3(h.x, -h.y, -h.z);
        glm::vec3 p101 = center + glm::vec3(h.x, -h.y, h.z);
        glm::vec3 p110 = center + glm::vec3(h.x, h.y, -h.z);
        glm::vec3 p111 = center + glm::vec3(h.x, h.y, h.z);

        AddTriangle(p000, p010, p110, color);
        AddTriangle(p000, p110, p100, color);

        AddTriangle(p001, p101, p111, color);
        AddTriangle(p001, p111, p011, color);

        AddTriangle(p000, p001, p011, color);
        AddTriangle(p000, p011, p010, color);

        AddTriangle(p100, p110, p111, color);
        AddTriangle(p100, p111, p101, color);

        AddTriangle(p010, p011, p111, color);
        AddTriangle(p010, p111, p110, color);

        AddTriangle(p000, p100, p101, color);
        AddTriangle(p000, p101, p001, color);
    };

    // Wooden colors
    const glm::vec3 darkWood(0.22f, 0.075f, 0.025f);
    const glm::vec3 wood(0.42f, 0.19f, 0.065f);
    const glm::vec3 lightWood(0.58f, 0.31f, 0.12f);

    // Bottom of the boat
    glm::vec3 keelBack(0.0f, 0.0f, -3.5f);
    glm::vec3 keelMiddle(0.0f, 0.0f, 1.8f);
    glm::vec3 keelFront(0.0f, 0.0f, 3.8f);

    // Left bottom edge
    glm::vec3 bottomLeftBack(-0.85f, 0.0f, -3.5f);
    glm::vec3 bottomLeftMiddle(-0.8f, 0.0f, 1.5f);

    // Right bottom edge
    glm::vec3 bottomRightBack(0.85f, 0.0f, -3.5f);
    glm::vec3 bottomRightMiddle(0.8f, 0.0f, 1.5f);

    // Upper edges of the hull
    glm::vec3 leftBack(-1.55f, 1.05f, -3.5f);
    glm::vec3 leftMiddle(-1.65f, 1.05f, 1.7f);
    glm::vec3 leftFront(0.0f, 1.05f, 4.0f);

    glm::vec3 rightBack(1.55f, 1.05f, -3.5f);
    glm::vec3 rightMiddle(1.65f, 1.05f, 1.7f);
    glm::vec3 rightFront(0.0f, 1.05f, 4.0f);

    // Hull bottom
    AddTriangle(
        keelBack, bottomRightBack, bottomRightMiddle, darkWood
    );

    AddTriangle(
        keelBack, bottomRightMiddle, keelMiddle, darkWood
    );

    AddTriangle(
        keelBack, keelMiddle, bottomLeftMiddle, darkWood
    );

    AddTriangle(
        keelBack, bottomLeftMiddle, bottomLeftBack, darkWood
    );

    AddTriangle(
        keelMiddle, bottomRightMiddle, keelFront, darkWood
    );

    AddTriangle(
        keelMiddle, keelFront, bottomLeftMiddle, darkWood
    );

    // Left sloping hull
    AddTriangle(
        bottomLeftBack, leftBack, leftMiddle, wood
    );

    AddTriangle(
        bottomLeftBack, leftMiddle, bottomLeftMiddle, wood
    );

    AddTriangle(
        bottomLeftMiddle, leftMiddle, leftFront, wood
    );

    AddTriangle(
        bottomLeftMiddle, leftFront, keelFront, wood
    );

    // Right sloping hull
    AddTriangle(
        bottomRightBack, bottomRightMiddle, rightMiddle, wood
    );

    AddTriangle(
        bottomRightBack, rightMiddle, rightBack, wood
    );

    AddTriangle(
        bottomRightMiddle, keelFront, rightFront, wood
    );

    AddTriangle(
        bottomRightMiddle, rightFront, rightMiddle, wood
    );

    // Back wall
    AddTriangle(
        bottomLeftBack, bottomRightBack, rightBack, wood
    );

    AddTriangle(
        bottomLeftBack, rightBack, leftBack, wood
    );

    // Pointed front
    AddTriangle(
        bottomLeftMiddle, leftMiddle, leftFront, wood
    );

    AddTriangle(
        bottomRightMiddle, rightFront, rightMiddle, wood
    );

    // Interior floor
    AddBox(
        glm::vec3(0.0f, 0.72f, -0.25f),
        glm::vec3(2.45f, 0.12f, 4.8f),
        lightWood
    );

    // First wooden seat
    AddBox(
        glm::vec3(0.0f, 0.88f, -1.65f),
        glm::vec3(2.5f, 0.20f, 0.42f),
        lightWood
    );

    // Second wooden seat
    AddBox(
        glm::vec3(0.0f, 0.88f, 0.75f),
        glm::vec3(2.3f, 0.20f, 0.42f),
        lightWood
    );

    // Left side rail
    AddBox(
        glm::vec3(-1.48f, 1.12f, -0.8f),
        glm::vec3(0.18f, 0.18f, 5.2f),
        lightWood
    );

    // Right side rail
    AddBox(
        glm::vec3(1.48f, 1.12f, -0.8f),
        glm::vec3(0.18f, 0.18f, 5.2f),
        lightWood
    );

    // Back rail
    AddBox(
        glm::vec3(0.0f, 1.12f, -3.45f),
        glm::vec3(2.9f, 0.18f, 0.18f),
        lightWood
    );

    vertexCount = static_cast<GLsizei>(vertices.size() / 9);

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    GLsizei stride = 9 * sizeof(float);

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE, stride,
        (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(
        2, 3, GL_FLOAT, GL_FALSE, stride,
        (void*)(6 * sizeof(float))
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void Boat::Draw(Shader& shader, float time)
{
    if (VAO == 0)
        return;

    float bobbing = std::sin(time * 1.5f) * 0.08f;
    float rocking = std::sin(time * 1.2f) * 0.025f;

    float sailing = std::sin(time * 0.35f) * 3.0f;
    glm::mat4 model(1.0f);

    model = glm::translate(
        model,
        position + glm::vec3(sailing, bobbing, 0.0f)

    );

    model = glm::rotate(
        model,
        rocking,
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    // Increase boat size by 25%
    model = glm::scale(
        model,
        glm::vec3(1.25f, 1.25f, 1.25f)
    );

    shader.setMat4("model", model);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);

    shader.setFloat("alpha", 1.0f);

    // Brown wooden appearance
    shader.setVec3(
        "objectColor",
        glm::vec3(0.42f, 0.19f, 0.065f)
    );

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}

void Boat::Shutdown()
{
    if (VBO != 0)
    {
        glDeleteBuffers(1, &VBO);
        VBO = 0;
    }

    if (VAO != 0)
    {
        glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }

    vertexCount = 0;
}
