
#include "WaterPark.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstdint>
#include <algorithm>

namespace
{
    constexpr float PI = 3.14159265f;
    constexpr int SEGMENTS = 32;

    float Clamp01(float value)
    {
        return std::max(0.0f, std::min(1.0f, value));
    }
}

WaterPark::WaterPark()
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
        6 * sizeof(float), (void*)0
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

WaterPark::~WaterPark()
{
    Shutdown();
}

void WaterPark::Shutdown()
{
    if (EBO)
    {
        glDeleteBuffers(1, &EBO);
        EBO = 0;
    }

    if (VBO)
    {
        glDeleteBuffers(1, &VBO);
        VBO = 0;
    }

    if (VAO)
    {
        glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }
}

// ============================================================
// ADD BOX
// ============================================================

void WaterPark::AddBox(
    glm::vec3 center,
    glm::vec3 size,
    glm::vec3 color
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

    const int faces[6][4] =
    {
        {0, 3, 2, 1},
        {4, 5, 6, 7},
        {0, 4, 7, 3},
        {1, 2, 6, 5},
        {0, 1, 5, 4},
        {3, 7, 6, 2}
    };

    for (int f = 0; f < 6; f++)
    {
        glm::vec3 normal = glm::normalize(
            glm::cross(
                p[faces[f][1]] - p[faces[f][0]],
                p[faces[f][2]] - p[faces[f][0]]
            )
        );

        unsigned int base =
            static_cast<unsigned int>(vertices.size() / 6);

        for (int j = 0; j < 4; j++)
        {
            glm::vec3 v = p[faces[f][j]];

            vertices.push_back(v.x);
            vertices.push_back(v.y);
            vertices.push_back(v.z);

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }

        indices.push_back(base);
        indices.push_back(base + 1);
        indices.push_back(base + 2);

        indices.push_back(base);
        indices.push_back(base + 2);
        indices.push_back(base + 3);
    }

    (void)color;
}

// ============================================================
// ADD CYLINDER
// ============================================================

void WaterPark::AddCylinder(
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
        std::abs(direction.y) < 0.9f
        ? glm::vec3(0, 1, 0)
        : glm::vec3(1, 0, 0);

    glm::vec3 right = glm::normalize(
        glm::cross(direction, helper)
    );

    glm::vec3 forward = glm::normalize(
        glm::cross(direction, right)
    );

    unsigned int base =
        static_cast<unsigned int>(vertices.size() / 6);

    for (int ring = 0; ring < 2; ring++)
    {
        glm::vec3 center = ring == 0 ? start : end;

        for (int i = 0; i < SEGMENTS; i++)
        {
            float angle = 2.0f * PI * i / SEGMENTS;

            glm::vec3 normal = glm::normalize(
                right * std::cos(angle) +
                forward * std::sin(angle)
            );

            glm::vec3 v = center + normal * radius;

            vertices.push_back(v.x);
            vertices.push_back(v.y);
            vertices.push_back(v.z);

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }
    }

    for (int i = 0; i < SEGMENTS; i++)
    {
        unsigned int next = (i + 1) % SEGMENTS;

        unsigned int a = base + i;
        unsigned int b = base + next;
        unsigned int c = base + SEGMENTS + i;
        unsigned int d = base + SEGMENTS + next;

        indices.push_back(a);
        indices.push_back(b);
        indices.push_back(c);

        indices.push_back(b);
        indices.push_back(d);
        indices.push_back(c);
    }

    (void)color;
}

// ============================================================
// BUILD GEOMETRY
// ============================================================

void WaterPark::BuildGeometry()
{
    unsigned int start = 0;

    auto AddQuad = [&](
        glm::vec3 a,
        glm::vec3 b,
        glm::vec3 c,
        glm::vec3 d)
    {
        glm::vec3 crossValue = glm::cross(b - a, c - a);

        if (glm::length(crossValue) < 0.0001f)
            return;

        glm::vec3 normal = glm::normalize(crossValue);

        unsigned int base =
            static_cast<unsigned int>(vertices.size() / 6);

        glm::vec3 p[4] = { a, b, c, d };

        for (int j = 0; j < 4; j++)
        {
            vertices.push_back(p[j].x);
            vertices.push_back(p[j].y);
            vertices.push_back(p[j].z);

            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);
        }

        indices.push_back(base);
        indices.push_back(base + 1);
        indices.push_back(base + 2);

        indices.push_back(base);
        indices.push_back(base + 2);
        indices.push_back(base + 3);
    };

    // --------------------------------------------------------
    // 0 - FERRIS WHEEL SUPPORTS
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    const glm::vec3 wheelCenter(-7.0f, 4.0f, 0.0f);

    AddCylinder(
        glm::vec3(-9.5f, 0.0f, -0.55f),
        wheelCenter,
        0.25f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-4.5f, 0.0f, -0.55f),
        wheelCenter,
        0.25f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-9.5f, 0.0f, 0.55f),
        wheelCenter,
        0.25f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-4.5f, 0.0f, 0.55f),
        wheelCenter,
        0.25f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-9.5f, 0.15f, -0.55f),
        glm::vec3(-4.5f, 0.15f, 0.55f),
        0.16f,
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.16f, 0.22f, 0.36f)
        });

    // --------------------------------------------------------
    // 1 - FERRIS WHEEL
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    const float wheelRadius = 3.2f;

    for (int i = 0; i < SEGMENTS; i++)
    {
        float a1 = 2.0f * PI * i / SEGMENTS;
        float a2 = 2.0f * PI * (i + 1) / SEGMENTS;

        glm::vec3 p1(
            wheelCenter.x + wheelRadius * std::cos(a1),
            wheelCenter.y + wheelRadius * std::sin(a1),
            0.0f
        );

        glm::vec3 p2(
            wheelCenter.x + wheelRadius * std::cos(a2),
            wheelCenter.y + wheelRadius * std::sin(a2),
            0.0f
        );

        AddCylinder(p1, p2, 0.13f, glm::vec3(1));
    }

    for (int i = 0; i < SEGMENTS; i++)
    {
        float a1 = 2.0f * PI * i / SEGMENTS;
        float a2 = 2.0f * PI * (i + 1) / SEGMENTS;

        glm::vec3 p1(
            wheelCenter.x + (wheelRadius - 0.28f) * std::cos(a1),
            wheelCenter.y + (wheelRadius - 0.28f) * std::sin(a1),
            0.0f
        );

        glm::vec3 p2(
            wheelCenter.x + (wheelRadius - 0.28f) * std::cos(a2),
            wheelCenter.y + (wheelRadius - 0.28f) * std::sin(a2),
            0.0f
        );

        AddCylinder(p1, p2, 0.075f, glm::vec3(1));
    }

    for (int i = 0; i < 12; i++)
    {
        float angle = 2.0f * PI * i / 12.0f;

        glm::vec3 end(
            wheelCenter.x + wheelRadius * std::cos(angle),
            wheelCenter.y + wheelRadius * std::sin(angle),
            0.0f
        );

        AddCylinder(
            wheelCenter,
            end,
            0.10f,
            glm::vec3(1)
        );
    }

    AddCylinder(
        wheelCenter + glm::vec3(0, 0, -0.45f),
        wheelCenter + glm::vec3(0, 0, 0.45f),
        0.38f,
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.88f, 0.035f, 0.12f)
        });

    // --------------------------------------------------------
    // 2 TO 9 - FERRIS WHEEL CABINS
    // --------------------------------------------------------

    const glm::vec3 cabinColors[8] =
    {
        glm::vec3(1.0f, 0.08f, 0.08f),
        glm::vec3(1.0f, 0.62f, 0.02f),
        glm::vec3(0.05f, 0.85f, 0.20f),
        glm::vec3(0.05f, 0.35f, 1.0f),
        glm::vec3(0.65f, 0.05f, 0.95f),
        glm::vec3(1.0f, 0.10f, 0.55f),
        glm::vec3(0.02f, 0.80f, 0.90f),
        glm::vec3(1.0f, 0.90f, 0.02f)
    };

    for (int i = 0; i < 8; i++)
    {
        start = static_cast<unsigned int>(indices.size());

        AddCylinder(
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, -0.75f, 0.0f),
            0.075f,
            glm::vec3(1)
        );

        AddBox(
            glm::vec3(0.0f, -1.10f, 0.0f),
            glm::vec3(0.90f, 0.80f, 0.85f),
            glm::vec3(1)
        );

        AddBox(
            glm::vec3(0.0f, -0.68f, 0.0f),
            glm::vec3(1.05f, 0.15f, 1.0f),
            glm::vec3(1)
        );

        batches.push_back({
            start,
            static_cast<unsigned int>(indices.size()) - start,
            cabinColors[i]
            });
    }

    // --------------------------------------------------------
    // 10 - SLIDE SUPPORT STRUCTURE
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    AddCylinder(
        glm::vec3(-0.5f, 0.0f, -1.55f),
        glm::vec3(-0.5f, 6.0f, -1.55f),
        0.22f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-0.5f, 0.0f, 1.55f),
        glm::vec3(-0.5f, 6.0f, 1.55f),
        0.22f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(3.0f, 0.0f, -1.55f),
        glm::vec3(3.0f, 4.1f, -1.55f),
        0.20f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(3.0f, 0.0f, 1.55f),
        glm::vec3(3.0f, 4.1f, 1.55f),
        0.20f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(6.5f, 0.0f, -1.55f),
        glm::vec3(6.5f, 2.0f, -1.55f),
        0.18f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(6.5f, 0.0f, 1.55f),
        glm::vec3(6.5f, 2.0f, 1.55f),
        0.18f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-0.5f, 0.5f, -1.55f),
        glm::vec3(3.0f, 3.5f, -1.55f),
        0.12f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-0.5f, 3.5f, 1.55f),
        glm::vec3(3.0f, 0.5f, 1.55f),
        0.12f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(3.0f, 0.4f, -1.55f),
        glm::vec3(6.5f, 1.7f, -1.55f),
        0.11f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(3.0f, 1.7f, 1.55f),
        glm::vec3(6.5f, 0.4f, 1.55f),
        0.11f,
        glm::vec3(1)
    );

    for (int i = 0; i < 7; i++)
    {
        float x = -0.2f + i * 0.42f;
        float y = 5.6f - i * 0.55f;

        AddBox(
            glm::vec3(x, y, -2.25f),
            glm::vec3(0.65f, 0.13f, 0.85f),
            glm::vec3(1)
        );
    }

    AddCylinder(
        glm::vec3(-0.5f, 0.2f, -2.65f),
        glm::vec3(-0.5f, 6.1f, -2.65f),
        0.10f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(2.3f, 0.2f, -2.65f),
        glm::vec3(2.3f, 4.5f, -2.65f),
        0.10f,
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.85f, 0.48f, 0.06f)
        });

    // --------------------------------------------------------
    // 11 - SLIDE AND RECEIVING POOL
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    const int slideParts = 36;

    const float slideStartX = -0.5f;
    const float slideEndX = 9.0f;

    for (int i = 0; i < slideParts; i++)
    {
        float t1 = static_cast<float>(i) / slideParts;
        float t2 = static_cast<float>(i + 1) / slideParts;

        float x1 = slideStartX + (slideEndX - slideStartX) * t1;
        float x2 = slideStartX + (slideEndX - slideStartX) * t2;

        float y1 = 6.0f - 5.0f * t1;
        float y2 = 6.0f - 5.0f * t2;

        y1 -= 0.45f * std::sin(t1 * PI);
        y2 -= 0.45f * std::sin(t2 * PI);

        glm::vec3 left1(x1, y1 + 0.22f, -1.65f);
        glm::vec3 middle1(x1, y1, 0.0f);
        glm::vec3 right1(x1, y1 + 0.22f, 1.65f);

        glm::vec3 left2(x2, y2 + 0.22f, -1.65f);
        glm::vec3 middle2(x2, y2, 0.0f);
        glm::vec3 right2(x2, y2 + 0.22f, 1.65f);

        AddQuad(left1, middle1, middle2, left2);
        AddQuad(middle1, right1, right2, middle2);

        glm::vec3 leftTop1 = left1 + glm::vec3(0, 0.65f, 0);
        glm::vec3 leftTop2 = left2 + glm::vec3(0, 0.65f, 0);

        glm::vec3 rightTop1 = right1 + glm::vec3(0, 0.65f, 0);
        glm::vec3 rightTop2 = right2 + glm::vec3(0, 0.65f, 0);

        AddQuad(left1, left2, leftTop2, leftTop1);
        AddQuad(right1, rightTop1, rightTop2, right2);

        AddCylinder(leftTop1, leftTop2, 0.10f, glm::vec3(1));
        AddCylinder(rightTop1, rightTop2, 0.10f, glm::vec3(1));
    }

    AddBox(
        glm::vec3(-0.85f, 6.05f, 0.0f),
        glm::vec3(1.8f, 0.35f, 4.0f),
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-1.55f, 6.0f, -1.85f),
        glm::vec3(-1.55f, 7.0f, -1.85f),
        0.09f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-1.55f, 6.0f, 1.85f),
        glm::vec3(-1.55f, 7.0f, 1.85f),
        0.09f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(-1.55f, 7.0f, -1.85f),
        glm::vec3(-1.55f, 7.0f, 1.85f),
        0.09f,
        glm::vec3(1)
    );

    // Pool base.
    AddBox(
        glm::vec3(10.0f, 0.20f, 0.0f),
        glm::vec3(4.5f, 0.40f, 4.8f),
        glm::vec3(1)
    );

    // Pool walls.
    AddBox(
        glm::vec3(10.0f, 0.65f, -2.35f),
        glm::vec3(4.5f, 0.65f, 0.18f),
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(10.0f, 0.65f, 2.35f),
        glm::vec3(4.5f, 0.65f, 0.18f),
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(7.8f, 0.65f, 0.0f),
        glm::vec3(0.18f, 0.65f, 4.8f),
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(12.2f, 0.65f, 0.0f),
        glm::vec3(0.18f, 0.65f, 4.8f),
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.015f, 0.78f, 0.98f)
        });

    // --------------------------------------------------------
    // 12 - SWING FRAME
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    const float swingX = 16.0f;

    AddCylinder(
        glm::vec3(14.0f, 0.0f, -1.3f),
        glm::vec3(15.0f, 6.0f, -1.3f),
        0.24f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(18.0f, 0.0f, -1.3f),
        glm::vec3(17.0f, 6.0f, -1.3f),
        0.24f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(14.0f, 0.0f, 1.3f),
        glm::vec3(15.0f, 6.0f, 1.3f),
        0.24f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(18.0f, 0.0f, 1.3f),
        glm::vec3(17.0f, 6.0f, 1.3f),
        0.24f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(15.0f, 6.0f, 0.0f),
        glm::vec3(17.0f, 6.0f, 0.0f),
        0.30f,
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(swingX, 6.15f, 0.0f),
        glm::vec3(3.0f, 0.35f, 0.65f),
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(1.0f, 0.78f, 0.02f)
        });

    // --------------------------------------------------------
    // 13 - SWING SEAT
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    AddCylinder(
        glm::vec3(-0.65f, 0.0f, 0.0f),
        glm::vec3(-0.65f, -2.5f, 0.0f),
        0.075f,
        glm::vec3(1)
    );

    AddCylinder(
        glm::vec3(0.65f, 0.0f, 0.0f),
        glm::vec3(0.65f, -2.5f, 0.0f),
        0.075f,
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(0.0f, -2.65f, 0.0f),
        glm::vec3(1.9f, 0.30f, 1.0f),
        glm::vec3(1)
    );

    AddBox(
        glm::vec3(0.0f, -2.25f, -0.42f),
        glm::vec3(1.9f, 0.75f, 0.16f),
        glm::vec3(1)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.02f, 0.78f, 0.95f)
        });

    // --------------------------------------------------------
    // 14 - WATER COVERING THE SLIDE
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    const int waterParts = 60;

    for (int i = 0; i < waterParts; i++)
    {
        float t1 = static_cast<float>(i) / waterParts;
        float t2 = static_cast<float>(i + 1) / waterParts;

        float x1 = -0.5f + 9.5f * t1;
        float x2 = -0.5f + 9.5f * t2;

        float y1 = 6.0f - 5.0f * t1
            - 0.45f * std::sin(t1 * PI);

        float y2 = 6.0f - 5.0f * t2
            - 0.45f * std::sin(t2 * PI);

        // Thin water layer above the slide.
        AddQuad(
            glm::vec3(x1, y1 + 0.045f, -1.35f),
            glm::vec3(x2, y2 + 0.045f, -1.35f),
            glm::vec3(x2, y2 + 0.045f, 1.35f),
            glm::vec3(x1, y1 + 0.045f, 1.35f)
        );
    }

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.06f, 0.75f, 1.0f)
        });

    // --------------------------------------------------------
    // 15 TO 20 - MOVING WATER STREAKS
    // --------------------------------------------------------

    for (int i = 0; i < 6; i++)
    {
        start = static_cast<unsigned int>(indices.size());

        // Each streak is a small strip across the slide.
        AddQuad(
            glm::vec3(0.0f, 0.0f, -1.20f),
            glm::vec3(0.0f, 0.0f, 1.20f),
            glm::vec3(0.30f, -0.16f, 1.20f),
            glm::vec3(0.30f, -0.16f, -1.20f)
        );

        batches.push_back({
            start,
            static_cast<unsigned int>(indices.size()) - start,
            glm::vec3(0.55f, 0.95f, 1.0f)
            });
    }

    // --------------------------------------------------------
    // 21 - WATERFALL FROM SLIDE INTO POOL
    // --------------------------------------------------------

    start = static_cast<unsigned int>(indices.size());

    AddQuad(
        glm::vec3(8.88f, 1.23f, -1.40f),
        glm::vec3(9.65f, 0.38f, -1.40f),
        glm::vec3(9.65f, 0.38f, 1.40f),
        glm::vec3(8.88f, 1.23f, 1.40f)
    );

    for (int i = 0; i < 12; i++)
    {
        float z = -1.30f + i * 0.22f;

        AddQuad(
            glm::vec3(8.94f, 1.18f, z),
            glm::vec3(9.68f, 0.40f, z),
            glm::vec3(9.68f, 0.40f, z + 0.045f),
            glm::vec3(8.94f, 1.18f, z + 0.045f)
        );
    }

    // Splash at the pool entrance.
    AddQuad(
        glm::vec3(9.55f, 0.405f, -1.35f),
        glm::vec3(10.65f, 0.405f, -1.35f),
        glm::vec3(10.65f, 0.405f, 1.35f),
        glm::vec3(9.55f, 0.405f, 1.35f)
    );

    batches.push_back({
        start,
        static_cast<unsigned int>(indices.size()) - start,
        glm::vec3(0.12f, 0.88f, 1.0f)
        });
}

// ============================================================
// DRAW
// ============================================================

void WaterPark::Draw(
    Shader& shader,
    const glm::vec3& position,
    float time
)
{
    if (VAO == 0 || batches.size() != 22)
        return;

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);

    glm::mat4 base = glm::translate(
        glm::mat4(1.0f),
        position
    );

    glBindVertexArray(VAO);

    auto DrawBatchAt = [&](int index, const glm::mat4& model)
    {
        const DrawBatch& batch = batches[index];

        shader.setMat4("model", model);
        shader.setVec3("objectColor", batch.color);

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
    };

    // Ferris wheel supports.
    DrawBatchAt(0, base);

    // Ferris wheel rotation.
    const glm::vec3 wheelCenter(-7.0f, 4.0f, 0.0f);
    const float wheelAngle = time * 0.45f;

    glm::mat4 wheelModel = glm::translate(
        base,
        wheelCenter
    );

    wheelModel = glm::rotate(
        wheelModel,
        wheelAngle,
        glm::vec3(0, 0, 1)
    );

    wheelModel = glm::translate(
        wheelModel,
        -wheelCenter
    );

    DrawBatchAt(1, wheelModel);

    // Ferris wheel cabins.
    const float wheelRadius = 3.2f;

    for (int i = 0; i < 8; i++)
    {
        float angle = 2.0f * PI * i / 8.0f;

        glm::vec3 cabinPosition(
            wheelRadius * std::cos(angle),
            wheelRadius * std::sin(angle),
            0.0f
        );

        glm::mat4 cabinModel = glm::translate(
            base,
            wheelCenter
        );

        cabinModel = glm::rotate(
            cabinModel,
            wheelAngle,
            glm::vec3(0, 0, 1)
        );

        cabinModel = glm::translate(
            cabinModel,
            cabinPosition
        );

        cabinModel = glm::rotate(
            cabinModel,
            -wheelAngle,
            glm::vec3(0, 0, 1)
        );

        DrawBatchAt(2 + i, cabinModel);
    }

    // Slide supports.
    DrawBatchAt(10, base);

    // Slide and pool.
    DrawBatchAt(11, base);

    // Swing frame.
    DrawBatchAt(12, base);

    // Swing animation.
    const float swingAngle = std::sin(time * 1.6f) * 0.32f;

    glm::mat4 swingModel = glm::translate(
        base,
        glm::vec3(16.0f, 6.0f, 0.0f)
    );

    swingModel = glm::rotate(
        swingModel,
        swingAngle,
        glm::vec3(0, 0, 1)
    );

    DrawBatchAt(13, swingModel);

    // --------------------------------------------------------
    // WATER FLOW
    // --------------------------------------------------------

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // Full water surface on the slide.
    shader.setFloat("alpha", 0.76f);

    DrawBatchAt(14, base);

    // Moving water streaks.
    shader.setFloat("alpha", 0.88f);

    for (int i = 0; i < 6; i++)
    {
        // Each strip starts at a different point.
        float progress = std::fmod(
            time * 0.22f + i / 6.0f,
            1.0f
        );

        float x = -0.35f + progress * 8.8f;

        float t = Clamp01((x + 0.5f) / 9.5f);

        float y = 6.0f - 5.0f * t
            - 0.45f * std::sin(t * PI);

        glm::mat4 streakModel = glm::translate(
            base,
            glm::vec3(x, y + 0.11f, 0.0f)
        );

        DrawBatchAt(15 + i, streakModel);
    }

    // Waterfall animation.
    shader.setFloat("alpha", 0.72f);

    float waterfallMovement = std::sin(time * 5.0f) * 0.025f;

    glm::mat4 waterfallModel = glm::translate(
        base,
        glm::vec3(0.0f, waterfallMovement, 0.0f)
    );

    DrawBatchAt(21, waterfallModel);

    // Restore OpenGL state.
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    shader.setFloat("alpha", 1.0f);

    glBindVertexArray(0);
}
