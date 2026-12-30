#include "Submarine.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <cmath>

namespace
{
    constexpr float PI = 3.14159265f;

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
    };

    std::vector<Vertex> vertices;

    void AddTriangle(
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
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& d,
        const glm::vec3& color
    )
    {
        AddTriangle(a, b, c, color);
        AddTriangle(a, c, d, color);
    }

    void AddBox(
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

        AddQuad(p[0], p[1], p[2], p[3], color);
        AddQuad(p[5], p[4], p[7], p[6], color);
        AddQuad(p[4], p[0], p[3], p[7], color);
        AddQuad(p[1], p[5], p[6], p[2], color);
        AddQuad(p[3], p[2], p[6], p[7], color);
        AddQuad(p[4], p[5], p[1], p[0], color);
    }

    void AddCylinder(
        float radius,
        float length,
        const glm::vec3& color,
        int segments = 32
    )
    {
        float halfLength = length * 0.5f;

        for (int i = 0; i < segments; i++)
        {
            float a1 = 2.0f * PI * i / segments;
            float a2 = 2.0f * PI * (i + 1) / segments;

            glm::vec3 p1(
                -halfLength,
                radius * std::cos(a1),
                radius * std::sin(a1)
            );

            glm::vec3 p2(
                halfLength,
                radius * std::cos(a1),
                radius * std::sin(a1)
            );

            glm::vec3 p3(
                halfLength,
                radius * std::cos(a2),
                radius * std::sin(a2)
            );

            glm::vec3 p4(
                -halfLength,
                radius * std::cos(a2),
                radius * std::sin(a2)
            );

            AddQuad(p1, p2, p3, p4, color);

            AddTriangle(
                glm::vec3(-halfLength, 0.0f, 0.0f),
                p4,
                p1,
                color
            );

            AddTriangle(
                glm::vec3(halfLength, 0.0f, 0.0f),
                p2,
                p3,
                color
            );
        }
    }

    void AddWindow(
        float x,
        float radius,
        const glm::vec3& color
    )
    {
        const int segments = 20;

        for (int i = 0; i < segments; i++)
        {
            float a1 = 2.0f * PI * i / segments;
            float a2 = 2.0f * PI * (i + 1) / segments;

            glm::vec3 center(x, 0.0f, 0.0f);

            glm::vec3 p1(
                x,
                radius * std::cos(a1),
                radius * std::sin(a1)
            );

            glm::vec3 p2(
                x,
                radius * std::cos(a2),
                radius * std::sin(a2)
            );

            AddTriangle(center, p1, p2, color);
        }
    }
}

Submarine::Submarine(const glm::vec3& position)
    : VAO(0),
    VBO(0),
    vertexCount(0),
    position(position)
{
    BuildGeometry();
}

Submarine::~Submarine()
{
    Shutdown();
}

void Submarine::BuildGeometry()
{
    vertices.clear();

    // Main submarine body
    AddCylinder(
        0.85f,
        6.0f,
        glm::vec3(1.0f, 0.85f, 0.0f),
        40
    );

    // Upper tower
    AddBox(
        glm::vec3(0.0f, 0.85f, 0.0f),
        glm::vec3(1.5f, 0.85f, 0.75f),
        glm::vec3(1.0f, 0.68f, 0.0f)
    );

    // Tower top
    AddBox(
        glm::vec3(0.0f, 1.32f, 0.0f),
        glm::vec3(0.75f, 0.18f, 0.45f),
        glm::vec3(0.18f, 0.20f, 0.22f)
    );

    // Front windows
    AddWindow(
        -2.8f,
        0.22f,
        glm::vec3(0.08f, 0.65f, 0.9f)
    );

    // Rear windows
    AddWindow(
        2.8f,
        0.22f,
        glm::vec3(0.08f, 0.65f, 0.9f)
    );

    // Side fins
    AddBox(
        glm::vec3(0.0f, -0.65f, 0.0f),
        glm::vec3(1.0f, 0.12f, 1.8f),
        glm::vec3(0.15f, 0.17f, 0.19f)
    );

    // Rear propeller support
    AddBox(
        glm::vec3(3.1f, 0.0f, 0.0f),
        glm::vec3(0.35f, 0.18f, 0.18f),
        glm::vec3(0.15f, 0.17f, 0.19f)
    );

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

void Submarine::Draw(Shader& shader, float time)
{
    if (VAO == 0)
        return;

    float bobbing = std::sin(time * 1.2f) * 0.06f;
    float rocking = std::sin(time * 0.8f) * 0.025f;
    float sailing = std::sin(time * 0.25f) * 2.0f;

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
    model = glm::scale(
        model,
        glm::vec3(1.6f)
    );

    shader.setMat4("model", model);
    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3(
        "objectColor",
        glm::vec3(1.0f, 1.0f, 1.0f)
    );

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}

void Submarine::Shutdown()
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