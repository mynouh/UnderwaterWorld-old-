
#include "Harbor.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <cstddef>

namespace
{
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
    };

    void AddFace(
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& d,
        const glm::vec3& normal)
    {
        unsigned int start =
            static_cast<unsigned int>(vertices.size());

        vertices.push_back({ a, normal });
        vertices.push_back({ b, normal });
        vertices.push_back({ c, normal });
        vertices.push_back({ d, normal });

        indices.insert(indices.end(),
            {
                start, start + 1, start + 2,
                start, start + 2, start + 3
            });
    }

    void AddBox(
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices,
        const glm::vec3& center,
        const glm::vec3& size)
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

        AddFace(vertices, indices, p100, p110, p111, p101, glm::vec3(1, 0, 0));
        AddFace(vertices, indices, p000, p001, p011, p010, glm::vec3(-1, 0, 0));
        AddFace(vertices, indices, p010, p011, p111, p110, glm::vec3(0, 1, 0));
        AddFace(vertices, indices, p000, p100, p101, p001, glm::vec3(0, -1, 0));
        AddFace(vertices, indices, p001, p101, p111, p011, glm::vec3(0, 0, 1));
        AddFace(vertices, indices, p000, p010, p110, p100, glm::vec3(0, 0, -1));
    }
}

Harbor::Harbor(const glm::vec3& position)
    : VAO(0),
    VBO(0),
    EBO(0),
    indexCount(0),
    position(position)
{
    BuildGeometry();
}

Harbor::~Harbor()
{
    Shutdown();
}

void Harbor::BuildGeometry()
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // Wooden deck planks.
    const int plankCount = 12;

    for (int i = 0; i < plankCount; ++i)
    {
        float z = -5.5f + i * 1.0f;

        AddBox(
            vertices,
            indices,
            glm::vec3(0.0f, 0.0f, z),
            glm::vec3(6.0f, 0.25f, 0.92f)
        );
    }

    // Side beams.
    AddBox(
        vertices, indices,
        glm::vec3(-3.05f, -0.18f, 0.0f),
        glm::vec3(0.3f, 0.35f, 12.2f)
    );

    AddBox(
        vertices, indices,
        glm::vec3(3.05f, -0.18f, 0.0f),
        glm::vec3(0.3f, 0.35f, 12.2f)
    );

    // Support pillars.
    for (int x = -1; x <= 1; ++x)
    {
        for (int z = -2; z <= 2; ++z)
        {
            AddBox(
                vertices,
                indices,
                glm::vec3(x * 2.5f, -1.0f, z * 2.5f),
                glm::vec3(0.35f, 2.0f, 0.35f)
            );
        }
    }

    // Mooring posts.
    for (int z = -1; z <= 1; ++z)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            AddBox(
                vertices,
                indices,
                glm::vec3(side * 2.65f, 0.65f, z * 4.5f),
                glm::vec3(0.45f, 1.3f, 0.45f)
            );

            AddBox(
                vertices,
                indices,
                glm::vec3(side * 2.65f, 1.35f, z * 4.5f),
                glm::vec3(0.65f, 0.18f, 0.65f)
            );
        }
    }

    indexCount = static_cast<GLsizei>(indices.size());

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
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

    glBindVertexArray(0);
}

void Harbor::Draw(Shader& shader)
{
    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);
    shader.setFloat("alpha", 1.0f);

    glm::mat4 model(1.0f);
    model = glm::translate(model, position);

    shader.setMat4("model", model);

    shader.setVec3(
        "objectColor",
        glm::vec3(0.38f, 0.20f, 0.09f)
    );

    glBindVertexArray(VAO);

    glDrawElements(
        GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_INT,
        nullptr
    );

    glBindVertexArray(0);
}

void Harbor::Shutdown()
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

    indexCount = 0;
}
