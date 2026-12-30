
#include "RocketPlatform.h"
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
    };

    struct Mesh
    {
        GLuint VAO = 0;
        GLuint VBO = 0;
        GLuint EBO = 0;
        GLsizei indexCount = 0;
    };

    Mesh platformMesh;
    Mesh boxMesh;
    Mesh cylinderMesh;
    Mesh coneMesh;

    void UploadMesh(
        Mesh& mesh,
        const std::vector<Vertex>& vertices,
        const std::vector<unsigned int>& indices)
    {
        mesh.indexCount = static_cast<GLsizei>(indices.size());

        glGenVertexArrays(1, &mesh.VAO);
        glGenBuffers(1, &mesh.VBO);
        glGenBuffers(1, &mesh.EBO);

        glBindVertexArray(mesh.VAO);

        glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(Vertex),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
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

    void AddQuad(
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

    void BuildBox(Mesh& mesh)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        glm::vec3 p000(-0.5f, -0.5f, -0.5f);
        glm::vec3 p001(-0.5f, -0.5f, 0.5f);
        glm::vec3 p010(-0.5f, 0.5f, -0.5f);
        glm::vec3 p011(-0.5f, 0.5f, 0.5f);

        glm::vec3 p100(0.5f, -0.5f, -0.5f);
        glm::vec3 p101(0.5f, -0.5f, 0.5f);
        glm::vec3 p110(0.5f, 0.5f, -0.5f);
        glm::vec3 p111(0.5f, 0.5f, 0.5f);

        AddQuad(vertices, indices, p100, p110, p111, p101, glm::vec3(1, 0, 0));
        AddQuad(vertices, indices, p000, p001, p011, p010, glm::vec3(-1, 0, 0));
        AddQuad(vertices, indices, p010, p011, p111, p110, glm::vec3(0, 1, 0));
        AddQuad(vertices, indices, p000, p100, p101, p001, glm::vec3(0, -1, 0));
        AddQuad(vertices, indices, p001, p101, p111, p011, glm::vec3(0, 0, 1));
        AddQuad(vertices, indices, p000, p010, p110, p100, glm::vec3(0, 0, -1));

        UploadMesh(mesh, vertices, indices);
    }

    void BuildCylinder(
        Mesh& mesh,
        int segments,
        float radius,
        float height)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        float half = height * 0.5f;

        for (int i = 0; i < segments; ++i)
        {
            float a1 = 2.0f * PI * i / segments;
            float a2 = 2.0f * PI * (i + 1) / segments;

            glm::vec3 n1(cos(a1), 0, sin(a1));
            glm::vec3 n2(cos(a2), 0, sin(a2));

            glm::vec3 p1(radius * cos(a1), -half, radius * sin(a1));
            glm::vec3 p2(radius * cos(a2), -half, radius * sin(a2));
            glm::vec3 p3(radius * cos(a2), half, radius * sin(a2));
            glm::vec3 p4(radius * cos(a1), half, radius * sin(a1));

            unsigned int start =
                static_cast<unsigned int>(vertices.size());

            vertices.push_back({ p1, n1 });
            vertices.push_back({ p2, n2 });
            vertices.push_back({ p3, n2 });
            vertices.push_back({ p4, n1 });

            indices.insert(indices.end(),
                {
                    start, start + 1, start + 2,
                    start, start + 2, start + 3
                });
        }

        UploadMesh(mesh, vertices, indices);
    }

    void BuildCone(
        Mesh& mesh,
        int segments,
        float radius,
        float height)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        float half = height * 0.5f;

        for (int i = 0; i < segments; ++i)
        {
            float a1 = 2.0f * PI * i / segments;
            float a2 = 2.0f * PI * (i + 1) / segments;

            glm::vec3 p1(radius * cos(a1), -half, radius * sin(a1));
            glm::vec3 p2(radius * cos(a2), -half, radius * sin(a2));
            glm::vec3 tip(0.0f, half, 0.0f);

            glm::vec3 normal1 =
                glm::normalize(glm::vec3(cos(a1), radius / height, sin(a1)));

            glm::vec3 normal2 =
                glm::normalize(glm::vec3(cos(a2), radius / height, sin(a2)));

            unsigned int start =
                static_cast<unsigned int>(vertices.size());

            vertices.push_back({ p1, normal1 });
            vertices.push_back({ p2, normal2 });
            vertices.push_back({ tip, glm::normalize(normal1 + normal2) });

            indices.insert(indices.end(),
                {
                    start, start + 1, start + 2
                });
        }

        UploadMesh(mesh, vertices, indices);
    }

    void DrawMesh(
        Shader& shader,
        const Mesh& mesh,
        const glm::mat4& model,
        const glm::vec3& color)
    {
        shader.setMat4("model", model);
        shader.setVec3("objectColor", color);

        glBindVertexArray(mesh.VAO);

        glDrawElements(
            GL_TRIANGLES,
            mesh.indexCount,
            GL_UNSIGNED_INT,
            nullptr
        );
    }

    glm::mat4 PartTransform(
        const glm::vec3& position,
        const glm::vec3& scale)
    {
        glm::mat4 model(1.0f);

        model = glm::translate(model, position);
        model = glm::scale(model, scale);

        return model;
    }
}

RocketPlatform::RocketPlatform(
    const glm::vec3& position)
    : VAO(0), VBO(0), EBO(0), position(position)
{
    BuildGeometry();
}

RocketPlatform::~RocketPlatform()
{
    Shutdown();
}

void RocketPlatform::BuildGeometry()
{
    BuildBox(platformMesh);
    BuildBox(boxMesh);

    BuildCylinder(
        cylinderMesh,
        32,
        0.38f,
        2.2f
    );

    BuildCone(
        coneMesh,
        32,
        0.38f,
        0.85f
    );
}

void RocketPlatform::Draw(
    Shader& shader,
    float time)
{
    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);
    shader.setFloat("alpha", 1.0f);

    glm::mat4 base =
        glm::translate(glm::mat4(1.0f), position);

    // Main platform.
    DrawMesh(
        shader,
        platformMesh,
        base * PartTransform(
            glm::vec3(0.0f, 0.25f, 0.0f),
            glm::vec3(5.0f, 0.5f, 5.0f)
        ),
        glm::vec3(0.12f, 0.32f, 0.42f)
    );

    // Four platform support blocks.
    for (int x = -1; x <= 1; x += 2)
    {
        for (int z = -1; z <= 1; z += 2)
        {
            DrawMesh(
                shader,
                boxMesh,
                base * PartTransform(
                    glm::vec3(x * 1.8f, -0.12f, z * 1.8f),
                    glm::vec3(0.35f, 0.35f, 0.35f)
                ),
                glm::vec3(0.85f, 0.48f, 0.12f)
            );
        }
    }

    // Launch tower.
    DrawMesh(
        shader,
        boxMesh,
        base * PartTransform(
            glm::vec3(-1.4f, 1.4f, 0.0f),
            glm::vec3(0.35f, 2.3f, 0.35f)
        ),
        glm::vec3(0.35f, 0.42f, 0.48f)
    );

    // Rocket sine-wave path.
    float rocketX = sin(time * 1.2f) * 2.0f;
    float rocketY = 3.0f + sin(time * 1.8f) * 0.7f;
    float rocketZ = cos(time * 0.8f) * 1.0f;

    glm::mat4 rocket =
        glm::translate(
            base,
            glm::vec3(rocketX, rocketY, rocketZ)
        );

    // Rocket body.
    DrawMesh(
        shader,
        cylinderMesh,
        rocket * PartTransform(
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(1.0f)
        ),
        glm::vec3(0.82f, 0.18f, 0.12f)
    );

    // Rocket nose.
    DrawMesh(
        shader,
        coneMesh,
        rocket * PartTransform(
            glm::vec3(0.0f, 1.5f, 0.0f),
            glm::vec3(1.0f)
        ),
        glm::vec3(0.95f, 0.72f, 0.20f)
    );

    // Rocket fins.
    for (int i = 0; i < 3; ++i)
    {
        float angle = 2.0f * PI * i / 3.0f;

        glm::mat4 fin = glm::rotate(
            rocket,
            angle,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        DrawMesh(
            shader,
            boxMesh,
            fin * PartTransform(
                glm::vec3(0.0f, -0.75f, 0.42f),
                glm::vec3(0.12f, 0.65f, 0.65f)
            ),
            glm::vec3(0.95f, 0.68f, 0.12f)
        );
    }

    glBindVertexArray(0);
}

void RocketPlatform::Shutdown()
{
    Mesh* meshes[] =
    {
        &platformMesh,
        &boxMesh,
        &cylinderMesh,
        &coneMesh
    };

    for (Mesh* mesh : meshes)
    {
        if (mesh->EBO != 0)
            glDeleteBuffers(1, &mesh->EBO);

        if (mesh->VBO != 0)
            glDeleteBuffers(1, &mesh->VBO);

        if (mesh->VAO != 0)
            glDeleteVertexArrays(1, &mesh->VAO);

        mesh->EBO = 0;
        mesh->VBO = 0;
        mesh->VAO = 0;
        mesh->indexCount = 0;
    }
}
