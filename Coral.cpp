
#include "Coral.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstddef>
#include <cstdint>

Coral::Coral()
    : VAO(0), VBO(0), EBO(0)
{
    BuildGeometry();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

Coral::~Coral()
{
    Shutdown();
}

void Coral::Shutdown()
{
    if (EBO != 0)
    {
        glDeleteBuffers(1, &EBO);
        EBO = 0;
    }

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
}

void Coral::AddBranch(
    glm::vec3 start,
    glm::vec3 end,
    float radius,
    glm::vec3 color
)
{
    glm::vec3 direction = end - start;

    if (glm::length(direction) < 0.0001f)
        return;

    direction = glm::normalize(direction);

    glm::vec3 helper =
        (std::abs(direction.y) < 0.9f)
        ? glm::vec3(0, 1, 0)
        : glm::vec3(1, 0, 0);

    glm::vec3 right =
        glm::normalize(glm::cross(direction, helper));

    glm::vec3 forward =
        glm::normalize(glm::cross(direction, right));

    const int segments = 8;

    unsigned int baseIndex =
        static_cast<unsigned int>(vertices.size() / 6);

    for (int ring = 0; ring < 2; ring++)
    {
        glm::vec3 center = (ring == 0) ? start : end;

        float currentRadius =
            (ring == 0) ? radius : radius * 0.75f;

        for (int i = 0; i < segments; i++)
        {
            float angle =
                2.0f * 3.14159265f * i / segments;

            glm::vec3 normal =
                glm::normalize(
                    right * std::cos(angle) +
                    forward * std::sin(angle)
                );

            glm::vec3 point =
                center + normal * currentRadius;

            vertices.push_back(point.x);
            vertices.push_back(point.y);
            vertices.push_back(point.z);

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }
    }

    for (int i = 0; i < segments; i++)
    {
        int next = (i + 1) % segments;

        unsigned int a = baseIndex + i;
        unsigned int b = baseIndex + next;
        unsigned int c = baseIndex + segments + i;
        unsigned int d = baseIndex + segments + next;

        indices.push_back(a);
        indices.push_back(c);
        indices.push_back(b);

        indices.push_back(b);
        indices.push_back(c);
        indices.push_back(d);
    }
}

void Coral::AddSphere(
    glm::vec3 center,
    float radius,
    glm::vec3 color
)
{
    const int rings = 8;
    const int segments = 12;

    unsigned int baseIndex =
        static_cast<unsigned int>(vertices.size() / 6);

    for (int r = 0; r <= rings; r++)
    {
        float phi =
            3.14159265f * r / rings;

        for (int s = 0; s <= segments; s++)
        {
            float theta =
                2.0f * 3.14159265f * s / segments;

            glm::vec3 normal(
                std::sin(phi) * std::cos(theta),
                std::cos(phi),
                std::sin(phi) * std::sin(theta)
            );

            glm::vec3 point =
                center + normal * radius;

            vertices.push_back(point.x);
            vertices.push_back(point.y);
            vertices.push_back(point.z);

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }
    }

    for (int r = 0; r < rings; r++)
    {
        for (int s = 0; s < segments; s++)
        {
            unsigned int a =
                baseIndex + r * (segments + 1) + s;

            unsigned int b = a + segments + 1;

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(a + 1);

            indices.push_back(a + 1);
            indices.push_back(b);
            indices.push_back(b + 1);
        }
    }
}

void Coral::BuildGeometry()
{
    // Red coral
    glm::vec3 red(0.85f, 0.12f, 0.16f);

    unsigned int start =
        static_cast<unsigned int>(indices.size());

    AddBranch({ 0, 0, 0 }, { 0, 1.5f, 0 }, 0.20f, red);
    AddBranch({ 0, 0.65f, 0 }, { -0.65f, 1.15f, 0 }, 0.15f, red);
    AddBranch({ 0, 1.0f, 0 }, { 0.65f, 1.65f, 0.1f }, 0.14f, red);
    AddBranch({ -0.65f, 1.15f, 0 }, { -0.85f, 1.8f, 0.1f }, 0.11f, red);
    AddBranch({ 0.65f, 1.65f, 0.1f }, { 0.85f, 2.1f, 0.15f }, 0.10f, red);

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        red,
        0.0f
        });

    // Purple coral
    glm::vec3 purple(0.55f, 0.18f, 0.85f);

    start = static_cast<unsigned int>(indices.size());

    AddBranch({ 1.3f, 0, 0 }, { 1.3f, 1.2f, 0 }, 0.17f, purple);
    AddBranch({ 1.3f, 0.5f, 0 }, { 0.85f, 1.0f, 0.1f }, 0.13f, purple);
    AddBranch({ 1.3f, 0.8f, 0 }, { 1.8f, 1.35f, -0.1f }, 0.13f, purple);

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        purple,
        1.5f
        });

    // Orange spherical coral
    glm::vec3 orange(1.0f, 0.42f, 0.08f);

    start = static_cast<unsigned int>(indices.size());

    AddSphere({ -1.2f, 0.35f, 0 }, 0.45f, orange);
    AddSphere({ -1.55f, 0.65f, 0.1f }, 0.25f, orange);
    AddSphere({ -0.85f, 0.7f, -0.1f }, 0.28f, orange);

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        orange,
        3.0f
        });

    // Green seaweed
    glm::vec3 green(0.12f, 0.65f, 0.24f);

    start = static_cast<unsigned int>(indices.size());

    AddBranch({ -0.3f, 0, 0.8f }, { -0.5f, 1.7f, 0.8f }, 0.055f, green);
    AddBranch({ 0.0f, 0, 0.9f }, { 0.25f, 1.4f, 0.9f }, 0.055f, green);
    AddBranch({ 0.3f, 0, 0.8f }, { 0.65f, 1.8f, 0.8f }, 0.055f, green);
    AddBranch({ 0.6f, 0, 0.9f }, { 0.45f, 1.2f, 0.9f }, 0.045f, green);

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        green,
        4.5f
        });
}

void Coral::Draw(
    Shader& shader,
    const glm::vec3& position,
    float scale,
    float time
)
{
    if (VAO == 0)
        return;

    glm::mat4 model(1.0f);

    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(scale));

    shader.setMat4("model", model);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);
    shader.setFloat("alpha", 1.0f);

    glBindVertexArray(VAO);

    for (const DrawBatch& batch : batches)
    {
        float pulse =
            0.5f + 0.5f * std::sin(time * 1.4f + batch.phase);

        float colorShift =
            0.5f + 0.5f * std::sin(time * 0.65f + batch.phase);

        glm::vec3 animatedColor = glm::mix(
            batch.color,
            glm::vec3(
                0.25f + 0.55f * colorShift,
                0.65f + 0.30f * pulse,
                0.85f
            ),
            0.70f
        );

        animatedColor *= 0.85f + pulse * 0.25f;

        shader.setVec3("objectColor", animatedColor);

        glDrawElements(
            GL_TRIANGLES,
            static_cast<GLsizei>(batch.indexCount),
            GL_UNSIGNED_INT,
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(
                    batch.indexOffset * sizeof(unsigned int)
                    )
                )
        );
    }

    glBindVertexArray(0);
}
