
#include "Terrain.h"

#include <cmath>
#include <cstdlib>
#include <algorithm>

#include <glm/gtc/matrix_transform.hpp>

Terrain::Terrain()
    : VAO(0),
    VBO(0),
    rockVAO(0),
    rockVBO(0),
    gridSize(100),
    size(100.0f)
{
    generateTerrain();
    generateRocks();
}

// ============================================================
// TERRAIN HEIGHT - UNCHANGED FOR COLLISION COMPATIBILITY
// ============================================================

float Terrain::GetHeight(float x, float z)
{
    float h =
        0.42f * std::sin(x * 0.12f) * std::cos(z * 0.11f)
        + 0.22f * std::sin((x + z) * 0.19f);

    float d = std::sqrt(
        (x - 25.0f) * (x - 25.0f) +
        (z - 25.0f) * (z - 25.0f)
    );

    if (d < 10.0f)
        h -= (10.0f - d) * 0.22f;

    float hill = std::sqrt(
        (x + 15.0f) * (x + 15.0f) +
        (z + 10.0f) * (z + 10.0f)
    );

    if (hill < 8.0f)
        h += (8.0f - hill) * 0.16f;

    return h;
}

// ============================================================
// TERRAIN GENERATION
// ============================================================

void Terrain::generateTerrain()
{
    auto tri = [this](
        glm::vec3 a,
        glm::vec3 b,
        glm::vec3 c)
    {
        glm::vec3 n = glm::normalize(
            glm::cross(b - a, c - a)
        );

        if (n.y < 0.0f)
            n = -n;

        glm::vec3 points[3] = { a, b, c };

        for (auto& p : points)
        {
            vertices.insert(
                vertices.end(),
                {
                    p.x, p.y, p.z,
                    n.x, n.y, n.z
                }
            );
        }
    };

    float step = size / gridSize;

    for (int z = 0; z < gridSize; z++)
    {
        for (int x = 0; x < gridSize; x++)
        {
            float xx = (x - gridSize / 2.0f) * step;
            float zz = (z - gridSize / 2.0f) * step;

            glm::vec3 a(xx, GetHeight(xx, zz), zz);
            glm::vec3 b(xx + step, GetHeight(xx + step, zz), zz);
            glm::vec3 c(xx, GetHeight(xx, zz + step), zz + step);
            glm::vec3 d(xx + step, GetHeight(xx + step, zz + step), zz + step);

            tri(a, c, b);
            tri(b, c, d);
        }
    }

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

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
}

// ============================================================
// ROCK GEOMETRY
// ============================================================

void Terrain::generateRocks()
{
    const float r = 0.5f;

    const float v[] =
    {
        -r,-r,-r,0,0,-1, r,-r,-r,0,0,-1, r,r,-r,0,0,-1,
         r,r,-r,0,0,-1, -r,r,-r,0,0,-1, -r,-r,-r,0,0,-1,

        -r,-r,r,0,0,1, r,-r,r,0,0,1, r,r,r,0,0,1,
         r,r,r,0,0,1, -r,r,r,0,0,1, -r,-r,r,0,0,1,

        -r,-r,-r,-1,0,0, -r,r,-r,-1,0,0, -r,r,r,-1,0,0,
        -r,r,r,-1,0,0, -r,-r,r,-1,0,0, -r,-r,-r,-1,0,0,

         r,-r,-r,1,0,0, r,r,r,1,0,0, r,r,-r,1,0,0,
         r,r,r,1,0,0, r,-r,r,1,0,0, r,-r,-r,1,0,0,

        -r,r,-r,0,1,0, -r,r,r,0,1,0, r,r,r,0,1,0,
         r,r,r,0,1,0, r,r,-r,0,1,0, -r,r,-r,0,1,0,

        -r,-r,-r,0,-1,0, r,-r,-r,0,-1,0, r,-r,r,0,-1,0,
         r,-r,r,0,-1,0, -r,-r,r,0,-1,0, -r,-r,-r,0,-1,0
    };

    rockVertices.assign(
        v,
        v + sizeof(v) / sizeof(float)
    );

    glGenVertexArrays(1, &rockVAO);
    glGenBuffers(1, &rockVBO);

    glBindVertexArray(rockVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rockVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        rockVertices.size() * sizeof(float),
        rockVertices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
}

// ============================================================
// DRAW HELPER
// ============================================================

void Terrain::drawPart(
    Shader& s,
    glm::mat4 m,
    glm::vec3 c)
{
    s.setVec3("objectColor", c);
    s.setMat4("model", m);

    glBindVertexArray(rockVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

// ============================================================
// DRAW TERRAIN AND UNDERWATER ENVIRONMENT
// ============================================================

void Terrain::Draw(Shader& s)
{
    // Natural sandy seabed color.
    s.setVec3(
        "objectColor",
        glm::vec3(0.62f, 0.53f, 0.37f)
    );

    s.setMat4("model", glm::mat4(1.0f));

    glBindVertexArray(VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        (GLsizei)(vertices.size() / 6)
    );

    // --------------------------------------------------------
    // ROCK FIELD
    // --------------------------------------------------------

    for (int i = 0; i < 30; i++)
    {
        float x = std::sin(i * 12.9898f) * 34.0f;
        float z = std::cos(i * 7.233f) * 34.0f;

        if (
            (std::abs(x) < 7.0f && z > 10.0f) ||
            (std::abs(x) < 6.0f && std::abs(z) < 7.0f) ||
            (x < -5.0f && x > -15.0f && z > -10.0f && z < 1.0f) ||
            (x > 5.0f && x < 15.0f && z > -10.0f && z < 1.0f)
            )
        {
            continue;
        }

        float sc = 0.55f + float(i % 4) * 0.18f;

        glm::mat4 m = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(
                x,
                GetHeight(x, z) + sc * 0.28f,
                z
            )
        );

        m = glm::rotate(
            m,
            float(i * 31) * 0.0174533f,
            glm::vec3(0, 1, 0)
        );

        m = glm::scale(
            m,
            glm::vec3(sc * 1.25f, sc * 0.72f, sc)
        );

        glm::vec3 color =
            (i % 3 == 0)
            ? glm::vec3(0.27f, 0.34f, 0.36f)
            : glm::vec3(0.36f, 0.34f, 0.29f);

        drawPart(s, m, color);
    }

    // --------------------------------------------------------
    // SEAWEED AND CORAL
    // --------------------------------------------------------

    for (int i = 0; i < 24; i++)
    {
        float x = std::sin(i * 4.17f) * 31.0f;
        float z = std::cos(i * 2.71f) * 31.0f;

        if (
            (std::abs(x) < 7.0f && z > 8.0f) ||
            (std::abs(x) < 6.0f && std::abs(z) < 7.0f)
            )
        {
            continue;
        }

        float y = GetHeight(x, z);
        float h = 1.0f + float(i % 4) * 0.35f;

        glm::vec3 green =
            (i % 2)
            ? glm::vec3(0.045f, 0.32f, 0.19f)
            : glm::vec3(0.07f, 0.43f, 0.24f);

        // Main seaweed stem
        glm::mat4 stem = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(x, y + h * 0.5f, z)
        );

        stem = glm::rotate(
            stem,
            std::sin(float(i)) * 0.22f,
            glm::vec3(0, 0, 1)
        );

        stem = glm::scale(
            stem,
            glm::vec3(0.16f, h, 0.16f)
        );

        drawPart(s, stem, green);

        // Side leaves
        for (int b = -1; b <= 1; b += 2)
        {
            glm::mat4 leaf = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(
                    x + b * 0.32f,
                    y + h * 0.58f,
                    z
                )
            );

            leaf = glm::rotate(
                leaf,
                float(b) * 0.55f,
                glm::vec3(0, 0, 1)
            );

            leaf = glm::scale(
                leaf,
                glm::vec3(0.58f, 0.13f, 0.18f)
            );

            drawPart(s, leaf, green);
        }

        // Coral branches
        if (i % 3 == 0)
        {
            glm::mat4 coral = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(
                    x + 0.65f,
                    y + 0.38f,
                    z + 0.25f
                )
            );

            coral = glm::scale(
                coral,
                glm::vec3(0.42f, 0.76f, 0.42f)
            );

            drawPart(
                s,
                coral,
                glm::vec3(0.68f, 0.20f, 0.22f)
            );

            glm::mat4 branch = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(
                    x + 0.92f,
                    y + 0.65f,
                    z + 0.25f
                )
            );

            branch = glm::rotate(
                branch,
                glm::radians(28.0f),
                glm::vec3(0, 0, 1)
            );

            branch = glm::scale(
                branch,
                glm::vec3(0.18f, 0.65f, 0.18f)
            );

            drawPart(
                s,
                branch,
                glm::vec3(0.78f, 0.28f, 0.20f)
            );
        }
    }

    // --------------------------------------------------------
    // SMALL SEABED STONES
    // --------------------------------------------------------

    for (int i = 0; i < 35; i++)
    {
        float x = std::sin(i * 8.31f) * 42.0f;
        float z = std::cos(i * 5.73f) * 42.0f;

        if (
            (std::abs(x) < 7.0f && z > 8.0f) ||
            (std::abs(x) < 6.0f && std::abs(z) < 7.0f) ||
            (std::abs(x - 10.0f) < 5.0f && z > -12.0f && z < 1.0f) ||
            (std::abs(x + 10.0f) < 5.0f && z > -12.0f && z < 1.0f)
            )
        {
            continue;
        }

        float sc = 0.12f + float(i % 4) * 0.07f;

        glm::mat4 stone = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(
                x,
                GetHeight(x, z) + sc * 0.35f,
                z
            )
        );

        stone = glm::rotate(
            stone,
            float(i * 17) * 0.0174533f,
            glm::vec3(0, 1, 0)
        );

        stone = glm::scale(
            stone,
            glm::vec3(sc * 1.4f, sc * 0.65f, sc)
        );

        glm::vec3 stoneColor(
            0.37f + (i % 3) * 0.025f,
            0.34f + (i % 2) * 0.025f,
            0.27f
        );

        drawPart(s, stone, stoneColor);
    }
}
