#include "Sailboat.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <cmath>
#include <cstddef>

namespace
{
    constexpr float PI = 3.14159265f;

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
    };

    void AddTriangle(
        std::vector<Vertex>& vertices,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& color
    )
    {
        glm::vec3 normal = glm::normalize(
            glm::cross(b - a, c - a)
        );

        vertices.push_back({ a, normal, color });
        vertices.push_back({ b, normal, color });
        vertices.push_back({ c, normal, color });
    }

    void AddQuad(
        std::vector<Vertex>& vertices,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& d,
        const glm::vec3& color
    )
    {
        AddTriangle(vertices, a, b, c, color);
        AddTriangle(vertices, a, c, d, color);
    }

    void AddBox(
        std::vector<Vertex>& vertices,
        const glm::vec3& center,
        const glm::vec3& size,
        const glm::vec3& color
    )
    {
        glm::vec3 h = size * 0.5f;

        glm::vec3 p[8] =
        {
            center + glm::vec3(-h.x, -h.y, -h.z),
            center + glm::vec3(h.x, -h.y, -h.z),
            center + glm::vec3(h.x,  h.y, -h.z),
            center + glm::vec3(-h.x,  h.y, -h.z),

            center + glm::vec3(-h.x, -h.y,  h.z),
            center + glm::vec3(h.x, -h.y,  h.z),
            center + glm::vec3(h.x,  h.y,  h.z),
            center + glm::vec3(-h.x,  h.y,  h.z)
        };

        AddQuad(vertices, p[0], p[1], p[2], p[3], color);
        AddQuad(vertices, p[5], p[4], p[7], p[6], color);
        AddQuad(vertices, p[4], p[0], p[3], p[7], color);
        AddQuad(vertices, p[1], p[5], p[6], p[2], color);
        AddQuad(vertices, p[3], p[2], p[6], p[7], color);
        AddQuad(vertices, p[4], p[5], p[1], p[0], color);
    }
}

Sailboat::Sailboat(const glm::vec3& position)
    : VAO(0),
    VBO(0),
    vertexCount(0),
    position(position)
{
    BuildGeometry();
}

Sailboat::~Sailboat()
{
    Shutdown();
}

void Sailboat::BuildGeometry()
{
    std::vector<Vertex> vertices;

    // Wooden boat colors
    const glm::vec3 brown(
        0.42f, 0.19f, 0.065f
    );

    const glm::vec3 darkBrown(
        0.24f, 0.09f, 0.025f
    );

    // Boat hull
    glm::vec3 frontTop(-2.0f, 0.0f, 0.0f);
    glm::vec3 rearTop(1.8f, 0.0f, 0.0f);

    glm::vec3 frontBottom(-1.55f, -0.55f, 0.0f);
    glm::vec3 rearBottom(1.45f, -0.55f, 0.0f);

    // Left side
    AddQuad(
        vertices,
        frontTop,
        frontBottom,
        rearBottom,
        rearTop,
        brown
    );

    // Right side
    AddQuad(
        vertices,
        glm::vec3(-2.0f, 0.0f, 0.0f),
        glm::vec3(1.8f, 0.0f, 0.0f),
        glm::vec3(1.45f, -0.55f, 0.0f),
        glm::vec3(-1.55f, -0.55f, 0.0f),
        brown
    );

    // Bottom of boat
    AddQuad(
        vertices,
        glm::vec3(-1.55f, -0.55f, -0.65f),
        glm::vec3(1.45f, -0.55f, -0.65f),
        glm::vec3(1.45f, -0.55f, 0.65f),
        glm::vec3(-1.55f, -0.55f, 0.65f),
        darkBrown
    );

    // Wooden deck
    AddBox(
        vertices,
        glm::vec3(-0.05f, 0.02f, 0.0f),
        glm::vec3(3.4f, 0.12f, 1.15f),
        glm::vec3(0.58f, 0.30f, 0.12f)
    );

    // Mast
    AddBox(
        vertices,
        glm::vec3(0.0f, 1.55f, 0.0f),
        glm::vec3(0.10f, 3.1f, 0.10f),
        darkBrown
    );

    // Main sail
    AddTriangle(
        vertices,
        glm::vec3(0.08f, 2.95f, 0.0f),
        glm::vec3(0.08f, 0.25f, 0.0f),
        glm::vec3(1.65f, 0.25f, 0.0f),
        glm::vec3(0.95f, 0.92f, 0.72f)
    );

    // Second sail
    AddTriangle(
        vertices,
        glm::vec3(-0.08f, 2.55f, 0.02f),
        glm::vec3(-0.08f, 0.35f, 0.02f),
        glm::vec3(-1.35f, 0.35f, 0.02f),
        glm::vec3(0.85f, 0.12f, 0.08f)
    );

    // Flag
    AddTriangle(
        vertices,
        glm::vec3(0.05f, 3.05f, 0.0f),
        glm::vec3(0.05f, 2.65f, 0.0f),
        glm::vec3(0.75f, 2.85f, 0.0f),
        glm::vec3(0.9f, 0.08f, 0.05f)
    );

    // Side railings
    AddBox(
        vertices,
        glm::vec3(0.0f, 0.18f, 0.55f),
        glm::vec3(2.8f, 0.12f, 0.08f),
        darkBrown
    );

    AddBox(
        vertices,
        glm::vec3(0.0f, 0.18f, -0.55f),
        glm::vec3(2.8f, 0.12f, 0.08f),
        darkBrown
    );

    // Upload geometry
    vertexCount = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(
        2, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, color)
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void Sailboat::Draw(Shader& shader, float time)
{
    if (VAO == 0)
        return;

    float bobbing = std::sin(time * 1.4f) * 0.07f;
    float rocking = std::sin(time * 1.1f) * 0.025f;
    float sailing = std::sin(time * 0.3f) * 1.5f;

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

    // Increase boat size
    model = glm::scale(
        model,
        glm::vec3(1.25f)
    );

    shader.setMat4("model", model);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);

    shader.setFloat("alpha", 1.0f);

    shader.setVec3(
        "objectColor",
        glm::vec3(0.42f, 0.16f, 0.045f)
    );

    glBindVertexArray(VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        vertexCount
    );

    glBindVertexArray(0);
}

void Sailboat::Shutdown()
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