
#include "House.h"

#include <vector>
#include <cmath>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

static const float PI = 3.14159265359f;

// ============================================================
// CONSTRUCTOR
// ============================================================

House::House()
    : VAO(0), VBO(0),
    sphereVAO(0), sphereVBO(0),
    cylinderVAO(0), cylinderVBO(0),
    coneVAO(0), coneVBO(0),
    pineappleVAO(0), pineappleVBO(0),
    sphereCount(0), cylinderCount(0),
    coneCount(0), pineappleCount(0),
    doorAngle(0.0f), doorOpen(false), lampOn(false)
{
    buildCube();
    buildSphere();
    buildCylinder();
    buildCone();
    buildPineappleShell();
}

// ============================================================
// UPDATE
// ============================================================

void House::Update(float deltaTime)
{
    float speed = 110.0f * deltaTime;

    if (doorOpen)
        doorAngle += speed;
    else
        doorAngle -= speed;

    doorAngle = glm::clamp(doorAngle, 0.0f, 100.0f);
}

// ============================================================
// BUILD CUBE
// ============================================================

void House::buildCube()
{
    float v[] = {
        -0.5f,-0.5f,0.5f, 0,0,1,
         0.5f,-0.5f,0.5f, 0,0,1,
         0.5f,0.5f,0.5f, 0,0,1,
         0.5f,0.5f,0.5f, 0,0,1,
        -0.5f,0.5f,0.5f, 0,0,1,
        -0.5f,-0.5f,0.5f, 0,0,1,

        -0.5f,-0.5f,-0.5f, 0,0,-1,
         0.5f,0.5f,-0.5f, 0,0,-1,
         0.5f,-0.5f,-0.5f, 0,0,-1,
         0.5f,0.5f,-0.5f, 0,0,-1,
        -0.5f,-0.5f,-0.5f, 0,0,-1,
        -0.5f,0.5f,-0.5f, 0,0,-1,

        -0.5f,-0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f,0.5f, -1,0,0,
        -0.5f,0.5f,0.5f, -1,0,0,
        -0.5f,0.5f,0.5f, -1,0,0,
        -0.5f,0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f,-0.5f, -1,0,0,

         0.5f,-0.5f,-0.5f, 1,0,0,
         0.5f,0.5f,0.5f, 1,0,0,
         0.5f,-0.5f,0.5f, 1,0,0,
         0.5f,0.5f,0.5f, 1,0,0,
         0.5f,-0.5f,-0.5f, 1,0,0,
         0.5f,0.5f,-0.5f, 1,0,0,

        -0.5f,0.5f,-0.5f, 0,1,0,
         0.5f,0.5f,0.5f, 0,1,0,
        -0.5f,0.5f,0.5f, 0,1,0,
         0.5f,0.5f,0.5f, 0,1,0,
        -0.5f,0.5f,-0.5f, 0,1,0,
         0.5f,0.5f,-0.5f, 0,1,0,

        -0.5f,-0.5f,-0.5f, 0,-1,0,
         0.5f,-0.5f,0.5f, 0,-1,0,
         0.5f,-0.5f,-0.5f, 0,-1,0,
         0.5f,-0.5f,0.5f, 0,-1,0,
        -0.5f,-0.5f,-0.5f, 0,-1,0,
        -0.5f,-0.5f,0.5f, 0,-1,0
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ============================================================
// BUILD SPHERE
// ============================================================

void House::buildSphere()
{
    std::vector<float> v;

    const int rings = 24;
    const int sectors = 32;

    for (int i = 0; i < rings; i++)
    {
        float a1 = PI * i / rings;
        float a2 = PI * (i + 1) / rings;

        for (int j = 0; j < sectors; j++)
        {
            float b1 = 2.0f * PI * j / sectors;
            float b2 = 2.0f * PI * (j + 1) / sectors;

            glm::vec3 p1(sin(a1) * cos(b1), cos(a1), sin(a1) * sin(b1));
            glm::vec3 p2(sin(a2) * cos(b1), cos(a2), sin(a2) * sin(b1));
            glm::vec3 p3(sin(a2) * cos(b2), cos(a2), sin(a2) * sin(b2));
            glm::vec3 p4(sin(a1) * cos(b2), cos(a1), sin(a1) * sin(b2));

            glm::vec3 points[6] = { p1,p2,p3,p1,p3,p4 };

            for (const glm::vec3& point : points)
            {
                v.insert(v.end(), {
                    point.x, point.y, point.z,
                    point.x, point.y, point.z
                    });
            }
        }
    }

    sphereCount = (GLsizei)(v.size() / 6);

    glGenVertexArrays(1, &sphereVAO);
    glGenBuffers(1, &sphereVBO);

    glBindVertexArray(sphereVAO);
    glBindBuffer(GL_ARRAY_BUFFER, sphereVBO);
    glBufferData(GL_ARRAY_BUFFER,
        v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ============================================================
// BUILD PINEAPPLE SHELL WITH FRONT OPENING
// ============================================================

void House::buildPineappleShell()
{
    std::vector<float> v;

    const int rings = 64;
    const int sectors = 96;

    for (int i = 0; i < rings; i++)
    {
        float a1 = PI * i / rings;
        float a2 = PI * (i + 1) / rings;

        for (int j = 0; j < sectors; j++)
        {
            float b1 = 2.0f * PI * j / sectors;
            float b2 = 2.0f * PI * (j + 1) / sectors;

            glm::vec3 p1(sin(a1) * cos(b1), cos(a1), sin(a1) * sin(b1));
            glm::vec3 p2(sin(a2) * cos(b1), cos(a2), sin(a2) * sin(b1));
            glm::vec3 p3(sin(a2) * cos(b2), cos(a2), sin(a2) * sin(b2));
            glm::vec3 p4(sin(a1) * cos(b2), cos(a1), sin(a1) * sin(b2));

            glm::vec3 center = (p1 + p2 + p3 + p4) * 0.25f;

            // Opening on the front of the pineapple.
            // It is shaped to leave room for the entrance door.
            bool insideOpening =
                center.z > 0.0f &&
                std::abs(center.x) < 0.39f &&
                center.y > -0.53f &&
                center.y < 0.04f;

            if (insideOpening)
                continue;

            glm::vec3 points[6] = { p1,p2,p3,p1,p3,p4 };

            for (const glm::vec3& point : points)
            {
                v.insert(v.end(), {
                    point.x, point.y, point.z,
                    point.x, point.y, point.z
                    });
            }
        }
    }

    pineappleCount = (GLsizei)(v.size() / 6);

    glGenVertexArrays(1, &pineappleVAO);
    glGenBuffers(1, &pineappleVBO);

    glBindVertexArray(pineappleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, pineappleVBO);

    glBufferData(GL_ARRAY_BUFFER,
        v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ============================================================
// BUILD CYLINDER
// ============================================================

void House::buildCylinder()
{
    std::vector<float> v;
    const int segments = 32;

    for (int i = 0; i < segments; i++)
    {
        float a1 = 2.0f * PI * i / segments;
        float a2 = 2.0f * PI * (i + 1) / segments;

        glm::vec3 p1(cos(a1), -0.5f, sin(a1));
        glm::vec3 p2(cos(a1), 0.5f, sin(a1));
        glm::vec3 p3(cos(a2), 0.5f, sin(a2));
        glm::vec3 p4(cos(a2), -0.5f, sin(a2));

        glm::vec3 points[6] = { p1,p2,p3,p1,p3,p4 };

        for (const glm::vec3& point : points)
        {
            v.insert(v.end(), {
                point.x, point.y, point.z,
                point.x, 0.0f, point.z
                });
        }

        v.insert(v.end(), {
            0,0.5f,0, 0,1,0,
            p3.x,0.5f,p3.z, 0,1,0,
            p2.x,0.5f,p2.z, 0,1,0,

            0,-0.5f,0, 0,-1,0,
            p4.x,-0.5f,p4.z, 0,-1,0,
            p1.x,-0.5f,p1.z, 0,-1,0
            });
    }

    cylinderCount = (GLsizei)(v.size() / 6);

    glGenVertexArrays(1, &cylinderVAO);
    glGenBuffers(1, &cylinderVBO);

    glBindVertexArray(cylinderVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cylinderVBO);
    glBufferData(GL_ARRAY_BUFFER,
        v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ============================================================
// BUILD CONE
// ============================================================

void House::buildCone()
{
    std::vector<float> v;
    const int segments = 32;

    for (int i = 0; i < segments; i++)
    {
        float a1 = 2.0f * PI * i / segments;
        float a2 = 2.0f * PI * (i + 1) / segments;

        glm::vec3 p1(cos(a1), -0.5f, sin(a1));
        glm::vec3 p2(cos(a2), -0.5f, sin(a2));
        glm::vec3 tip(0, 0.5f, 0);

        glm::vec3 n = glm::normalize(glm::cross(p2 - p1, tip - p1));
        glm::vec3 points[3] = { p1,p2,tip };

        for (const glm::vec3& point : points)
        {
            v.insert(v.end(), {
                point.x, point.y, point.z,
                n.x, n.y, n.z
                });
        }

        v.insert(v.end(), {
            0,-0.5f,0, 0,-1,0,
            p2.x,-0.5f,p2.z, 0,-1,0,
            p1.x,-0.5f,p1.z, 0,-1,0
            });
    }

    coneCount = (GLsizei)(v.size() / 6);

    glGenVertexArrays(1, &coneVAO);
    glGenBuffers(1, &coneVBO);

    glBindVertexArray(coneVAO);
    glBindBuffer(GL_ARRAY_BUFFER, coneVBO);
    glBufferData(GL_ARRAY_BUFFER,
        v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ============================================================
// DRAW HELPERS
// ============================================================

void House::drawPart(Shader& shader, glm::mat4 model, glm::vec3 color)
{
    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3("objectColor", color);
    shader.setMat4("model", model);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void House::DrawCube(Shader& shader, glm::mat4 model, glm::vec3 color)
{
    drawPart(shader, model, color);
}

void House::drawSphere(
    Shader& shader, glm::vec3 position,
    glm::vec3 scale, glm::vec3 color)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::scale(model, scale);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3("objectColor", color);
    shader.setMat4("model", model);

    glBindVertexArray(sphereVAO);
    glDrawArrays(GL_TRIANGLES, 0, sphereCount);
    glBindVertexArray(0);
}

void House::drawPineappleShell(
    Shader& shader, glm::vec3 position,
    glm::vec3 scale, glm::vec3 color)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::scale(model, scale);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3("objectColor", color);
    shader.setMat4("model", model);

    glBindVertexArray(pineappleVAO);
    glDrawArrays(GL_TRIANGLES, 0, pineappleCount);
    glBindVertexArray(0);
}

void House::drawCylinder(
    Shader& shader, glm::vec3 position,
    float radius, float height, glm::vec3 color)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::scale(model, glm::vec3(radius, height, radius));

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3("objectColor", color);
    shader.setMat4("model", model);

    glBindVertexArray(cylinderVAO);
    glDrawArrays(GL_TRIANGLES, 0, cylinderCount);
    glBindVertexArray(0);
}

void House::drawCone(
    Shader& shader, glm::vec3 position,
    float radius, float height, glm::vec3 color)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::scale(model, glm::vec3(radius, height, radius));

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setFloat("alpha", 1.0f);
    shader.setVec3("objectColor", color);
    shader.setMat4("model", model);

    glBindVertexArray(coneVAO);
    glDrawArrays(GL_TRIANGLES, 0, coneCount);
    glBindVertexArray(0);
}

// ============================================================
// HOUSE 1 - PINEAPPLE HOUSE
// ============================================================

void House::DrawPineappleHouse(Shader& shader, glm::vec3 p)
{
    glm::vec3 orange(0.96f, 0.48f, 0.035f);
    glm::vec3 yellow(1.0f, 0.68f, 0.12f);
    glm::vec3 darkOrange(0.58f, 0.25f, 0.025f);
    glm::vec3 green(0.06f, 0.38f, 0.09f);
    glm::vec3 leafLight(0.13f, 0.57f, 0.12f);
    glm::vec3 blue(0.04f, 0.34f, 0.65f);

    // Foundation
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.16f, 0)) *
        glm::scale(glm::mat4(1), glm::vec3(4.3f, 0.32f, 3.8f)),
        glm::vec3(0.34f, 0.16f, 0.035f));

    // Main pineapple body WITH OPENING
    drawPineappleShell(shader,
        p + glm::vec3(0, 2.15f, 0),
        glm::vec3(1.72f, 2.12f, 1.48f),
        orange);

    // Pineapple texture - skip the entrance opening
    for (int row = 0; row < 7; row++)
    {
        for (int col = -3; col <= 3; col++)
        {
            float x = col * 0.42f + (row % 2) * 0.20f;
            float y = 0.75f + row * 0.43f;

            if (std::abs(x) > 1.40f)
                continue;

            // Keep the front entrance clear
            if (std::abs(x) < 0.72f && y < 2.20f)
                continue;

            float z = 1.40f - std::abs(x) * 0.13f;

            drawSphere(shader,
                p + glm::vec3(x, y, z),
                glm::vec3(0.085f, 0.12f, 0.055f),
                (row + col) % 2 == 0 ? yellow : darkOrange);
        }
    }

    // Leaves
    drawCylinder(shader,
        p + glm::vec3(0, 4.12f, 0),
        0.22f, 0.42f, green);

    for (int i = 0; i < 11; i++)
    {
        float a = 2.0f * PI * i / 11.0f;

        glm::mat4 leaf = glm::translate(
            glm::mat4(1),
            p + glm::vec3(cos(a) * 0.25f, 4.55f, sin(a) * 0.25f));

        leaf = glm::rotate(leaf, a, glm::vec3(0, 1, 0));
        leaf = glm::rotate(leaf,
            glm::radians(i % 2 == 0 ? -22.0f : 22.0f),
            glm::vec3(0, 0, 1));
        leaf = glm::scale(leaf, glm::vec3(0.22f, 1.15f, 0.12f));

        drawPart(shader, leaf, i % 2 == 0 ? green : leafLight);
    }

    drawCone(shader,
        p + glm::vec3(0, 5.05f, 0),
        0.20f, 0.85f, leafLight);

    // ========================================================
    // INTERIOR - BACK WALL AND FLOOR
    // ========================================================

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 1.48f, -1.15f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.65f, 2.15f, 0.10f)),
        glm::vec3(0.16f, 0.075f, 0.025f));

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 0.43f, 0.0f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(2.65f, 0.12f, 2.25f)),
        glm::vec3(0.42f, 0.20f, 0.055f));

    // Carpet
    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 0.51f, 0.15f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.25f, 0.035f, 1.05f)),
        glm::vec3(0.65f, 0.035f, 0.045f));

    // ========================================================
    // SOFA
    // ========================================================

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 1.10f, -0.55f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.35f, 0.48f, 0.18f)),
        glm::vec3(0.55f, 0.08f, 0.025f));

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 0.84f, -0.28f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.40f, 0.16f, 0.55f)),
        glm::vec3(0.85f, 0.25f, 0.06f));

    for (float x : {-0.72f, 0.72f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1),
                p + glm::vec3(x, 0.98f, -0.28f)) *
            glm::scale(glm::mat4(1),
                glm::vec3(0.15f, 0.42f, 0.55f)),
            glm::vec3(0.52f, 0.08f, 0.025f));
    }

    for (float x : {-0.32f, 0.32f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1),
                p + glm::vec3(x, 1.08f, -0.43f)) *
            glm::scale(glm::mat4(1),
                glm::vec3(0.28f, 0.20f, 0.07f)),
            glm::vec3(1.0f, 0.48f, 0.12f));
    }

    // ========================================================
    // COFFEE TABLE
    // ========================================================

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 0.76f, 0.48f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(0.90f, 0.10f, 0.55f)),
        glm::vec3(0.42f, 0.19f, 0.055f));

    for (float x : {-0.36f, 0.36f})
    {
        for (float z : {0.28f, 0.68f})
        {
            DrawCube(shader,
                glm::translate(glm::mat4(1),
                    p + glm::vec3(x, 0.60f, z)) *
                glm::scale(glm::mat4(1),
                    glm::vec3(0.055f, 0.25f, 0.055f)),
                glm::vec3(0.30f, 0.12f, 0.035f));
        }
    }

    // Vase
    drawCylinder(shader,
        p + glm::vec3(0.0f, 0.91f, 0.48f),
        0.075f, 0.20f, glm::vec3(0.10f, 0.35f, 0.12f));

    drawSphere(shader,
        p + glm::vec3(0.0f, 1.04f, 0.48f),
        glm::vec3(0.09f, 0.11f, 0.09f),
        glm::vec3(0.90f, 0.25f, 0.08f));

    // ========================================================
    // TV AND TV STAND
    // ========================================================

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 1.55f, -1.02f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.05f, 0.70f, 0.12f)),
        glm::vec3(0.035f, 0.025f, 0.02f));

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 1.55f, -0.94f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(0.91f, 0.55f, 0.035f)),
        glm::vec3(0.025f, 0.18f, 0.32f));

    DrawCube(shader,
        glm::translate(glm::mat4(1),
            p + glm::vec3(0.0f, 0.98f, -0.90f)) *
        glm::scale(glm::mat4(1),
            glm::vec3(1.30f, 0.16f, 0.30f)),
        glm::vec3(0.30f, 0.13f, 0.045f));

    for (float x : {-0.48f, 0.48f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1),
                p + glm::vec3(x, 0.77f, -0.90f)) *
            glm::scale(glm::mat4(1),
                glm::vec3(0.08f, 0.28f, 0.10f)),
            glm::vec3(0.25f, 0.10f, 0.035f));
    }

    // ========================================================
    // INTERIOR LAMP
    // ========================================================

    drawCylinder(shader,
        p + glm::vec3(1.05f, 1.15f, -0.35f),
        0.045f, 0.60f, glm::vec3(0.28f, 0.12f, 0.035f));

    drawSphere(shader,
        p + glm::vec3(1.05f, 1.50f, -0.35f),
        glm::vec3(0.16f, 0.18f, 0.16f),
        lampOn
        ? glm::vec3(1.0f, 0.85f, 0.15f)
        : glm::vec3(0.85f, 0.48f, 0.08f));

    // ========================================================
    // WALL SHELVES AND BOOKS
    // ========================================================

    for (float y : {1.65f, 2.00f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1),
                p + glm::vec3(-1.00f, y, -0.65f)) *
            glm::scale(glm::mat4(1),
                glm::vec3(0.42f, 0.055f, 0.30f)),
            glm::vec3(0.38f, 0.17f, 0.045f));
    }

    for (int i = 0; i < 3; i++)
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1),
                p + glm::vec3(-1.12f + i * 0.12f, 2.13f, -0.62f)) *
            glm::scale(glm::mat4(1),
                glm::vec3(0.09f, 0.18f, 0.12f)),
            i % 2 == 0
            ? glm::vec3(0.10f, 0.25f, 0.65f)
            : glm::vec3(0.75f, 0.12f, 0.04f));
    }

    // ========================================================
    // ENTRANCE FRAME AND MOVING DOOR
    // ========================================================

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.05f, 1.42f)) *
        glm::scale(glm::mat4(1), glm::vec3(1.18f, 2.12f, 0.10f)),
        darkOrange);

    glm::mat4 door = glm::translate(
        glm::mat4(1),
        p + glm::vec3(-0.48f, 1.05f, 1.54f));

    door = glm::rotate(door,
        glm::radians(-doorAngle), glm::vec3(0, 1, 0));

    door = glm::translate(door, glm::vec3(0.48f, 0, 0));
    door = glm::scale(door, glm::vec3(0.92f, 1.92f, 0.09f));

    drawPart(shader, door, glm::vec3(0.015f, 0.045f, 0.18f));

    drawSphere(shader,
        p + glm::vec3(0.32f, 1.05f, 1.64f),
        glm::vec3(0.07f), yellow);

    // ========================================================
    // WINDOWS
    // ========================================================

    for (float x : {-1.05f, 1.05f})
    {
        drawSphere(shader,
            p + glm::vec3(x, 2.75f, 1.15f),
            glm::vec3(0.43f, 0.43f, 0.15f), darkOrange);

        drawSphere(shader,
            p + glm::vec3(x, 2.75f, 1.27f),
            glm::vec3(0.34f, 0.34f, 0.10f), blue);

        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.75f, 1.39f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.055f, 0.68f, 0.035f)),
            yellow);

        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.75f, 1.39f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.68f, 0.055f, 0.035f)),
            yellow);
    }

    // Front steps
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.27f, 1.85f)) *
        glm::scale(glm::mat4(1), glm::vec3(1.9f, 0.22f, 0.50f)),
        glm::vec3(0.62f, 0.35f, 0.09f));

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.13f, 2.18f)) *
        glm::scale(glm::mat4(1), glm::vec3(2.3f, 0.18f, 0.40f)),
        glm::vec3(0.75f, 0.48f, 0.14f));

    // Decorative pineapple details
    for (float x : {-1.25f, 1.25f})
    {
        for (float y : {1.15f, 1.85f, 3.45f})
        {
            drawSphere(shader,
                p + glm::vec3(x, y, 1.0f),
                glm::vec3(0.10f, 0.13f, 0.07f), yellow);
        }
    }

    // Garden bushes
    for (float x : {-2.0f, 2.0f})
    {
        drawSphere(shader,
            p + glm::vec3(x, 0.42f, 1.55f),
            glm::vec3(0.30f, 0.42f, 0.30f), green);

        drawSphere(shader,
            p + glm::vec3(x + 0.12f, 0.55f, 1.52f),
            glm::vec3(0.22f, 0.30f, 0.22f), leafLight);
    }

    // Exterior lamps
    for (float x : {-0.95f, 0.95f})
    {
        drawCylinder(shader,
            p + glm::vec3(x, 1.85f, 1.48f),
            0.055f, 0.28f, darkOrange);

        drawSphere(shader,
            p + glm::vec3(x, 2.04f, 1.48f),
            glm::vec3(0.13f),
            lampOn
            ? glm::vec3(1.0f, 0.85f, 0.15f)
            : glm::vec3(0.50f, 0.32f, 0.05f));
    }
}

// ============================================================
// HOUSE 2 - ROCK CAVE HOUSE
// ============================================================

void House::DrawRockHouse(Shader& shader, glm::vec3 p)
{
    glm::vec3 stone(0.25f, 0.30f, 0.35f);
    glm::vec3 stoneLight(0.42f, 0.47f, 0.51f);
    glm::vec3 stoneDark(0.11f, 0.15f, 0.19f);
    glm::vec3 brown(0.25f, 0.12f, 0.06f);

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.16f, 0)) *
        glm::scale(glm::mat4(1), glm::vec3(4.8f, 0.32f, 4.1f)),
        stoneDark);

    drawSphere(shader,
        p + glm::vec3(-1.30f, 1.30f, 0),
        glm::vec3(1.10f, 1.45f, 1.55f), stone);

    drawSphere(shader,
        p + glm::vec3(1.30f, 1.30f, 0),
        glm::vec3(1.10f, 1.45f, 1.55f), stoneDark);

    drawSphere(shader,
        p + glm::vec3(0, 2.65f, 0),
        glm::vec3(1.65f, 0.85f, 1.55f), stone);

    drawSphere(shader,
        p + glm::vec3(-1.85f, 2.10f, 0.40f),
        glm::vec3(0.65f, 0.75f, 0.90f), stoneLight);

    drawSphere(shader,
        p + glm::vec3(1.85f, 2.20f, 0.40f),
        glm::vec3(0.65f, 0.80f, 0.85f), stone);

    drawSphere(shader,
        p + glm::vec3(-0.90f, 3.10f, 0.20f),
        glm::vec3(0.85f, 0.48f, 0.95f), stoneDark);

    drawSphere(shader,
        p + glm::vec3(0.95f, 3.10f, 0.20f),
        glm::vec3(0.85f, 0.48f, 0.95f), stoneLight);

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.10f, 1.48f)) *
        glm::scale(glm::mat4(1), glm::vec3(1.30f, 2.10f, 0.10f)),
        glm::vec3(0.015f, 0.025f, 0.035f));

    for (int i = 0; i <= 10; i++)
    {
        float a = PI * i / 10.0f;
        float x = cos(a) * 0.78f;
        float y = 1.85f + sin(a) * 0.92f;

        drawSphere(shader,
            p + glm::vec3(x, y, 1.60f),
            glm::vec3(0.24f, 0.28f, 0.30f),
            i % 2 == 0 ? stoneLight : stoneDark);
    }

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.00f, 1.62f)) *
        glm::scale(glm::mat4(1), glm::vec3(0.95f, 1.75f, 0.09f)),
        brown);

    for (float x : {-0.30f, 0.0f, 0.30f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 1.00f, 1.68f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.035f, 1.60f, 0.025f)),
            glm::vec3(0.48f, 0.25f, 0.10f));
    }

    drawSphere(shader,
        p + glm::vec3(0.34f, 1.0f, 1.75f),
        glm::vec3(0.075f),
        glm::vec3(1.0f, 0.75f, 0.20f));

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.26f, 1.90f)) *
        glm::scale(glm::mat4(1), glm::vec3(1.8f, 0.22f, 0.48f)),
        stoneLight);

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.12f, 2.20f)) *
        glm::scale(glm::mat4(1), glm::vec3(2.2f, 0.18f, 0.38f)),
        stoneDark);

    for (int i = 0; i < 14; i++)
    {
        float x = -1.85f + (i % 7) * 0.60f;
        float y = 0.55f + (i / 7) * 1.65f;

        if (std::abs(x) < 0.80f && y < 2.10f)
            continue;

        drawSphere(shader,
            p + glm::vec3(x, y, 1.25f),
            glm::vec3(0.18f, 0.20f, 0.13f),
            i % 2 == 0 ? stoneLight : stoneDark);
    }

    for (int i = 0; i < 9; i++)
    {
        float x = -2.2f + i * 0.55f;

        drawSphere(shader,
            p + glm::vec3(x, 0.32f, 1.85f),
            glm::vec3(0.23f, 0.16f, 0.25f),
            i % 2 == 0 ? stone : stoneLight);
    }

    for (float x : {-1.15f, 1.15f})
    {
        drawCylinder(shader,
            p + glm::vec3(x, 1.65f, 1.62f),
            0.06f, 0.34f, brown);

        drawSphere(shader,
            p + glm::vec3(x, 1.88f, 1.62f),
            glm::vec3(0.15f),
            lampOn
            ? glm::vec3(1.0f, 0.60f, 0.08f)
            : glm::vec3(0.45f, 0.27f, 0.06f));
    }

    for (float x : {-2.35f, 2.35f})
    {
        drawSphere(shader,
            p + glm::vec3(x, 0.45f, 1.45f),
            glm::vec3(0.30f, 0.40f, 0.30f),
            glm::vec3(0.05f, 0.30f, 0.09f));
    }
}

// ============================================================
// HOUSE 3 - WOODEN HILL HOUSE
// ============================================================

void House::DrawHillHouse(Shader& shader, glm::vec3 p)
{
    glm::vec3 wall(0.72f, 0.43f, 0.23f);
    glm::vec3 wood(0.25f, 0.10f, 0.045f);
    glm::vec3 glass(0.035f, 0.30f, 0.55f);
    glm::vec3 trim(0.85f, 0.62f, 0.30f);

    // Foundation
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.16f, 0)) *
        glm::scale(glm::mat4(1), glm::vec3(4.7f, 0.32f, 4.2f)),
        glm::vec3(0.30f, 0.18f, 0.08f));

    // Main walls
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.65f, 0)) *
        glm::scale(glm::mat4(1), glm::vec3(3.9f, 2.9f, 3.5f)),
        wall);

    // Front wooden corner posts
    for (float x : {-1.82f, 1.82f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 1.65f, 1.80f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.16f, 2.9f, 0.16f)),
            wood);
    }

    // Horizontal wooden bands
    for (float y : {0.45f, 2.85f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(0, y, 1.82f)) *
            glm::scale(glm::mat4(1), glm::vec3(3.9f, 0.12f, 0.12f)),
            wood);
    }

    // Wooden gable roof
    glm::vec3 roofMain(0.30f, 0.13f, 0.065f);
    glm::vec3 roofEdge(0.18f, 0.075f, 0.035f);
    glm::vec3 roofHighlight(0.48f, 0.27f, 0.12f);

    glm::mat4 leftRoof = glm::translate(
        glm::mat4(1.0f), p + glm::vec3(-1.02f, 3.55f, 0.0f));

    leftRoof = glm::rotate(leftRoof,
        glm::radians(34.0f), glm::vec3(0, 0, 1));
    leftRoof = glm::scale(leftRoof, glm::vec3(2.65f, 0.20f, 4.25f));
    drawPart(shader, leftRoof, roofMain);

    glm::mat4 rightRoof = glm::translate(
        glm::mat4(1.0f), p + glm::vec3(1.02f, 3.55f, 0.0f));

    rightRoof = glm::rotate(rightRoof,
        glm::radians(-34.0f), glm::vec3(0, 0, 1));
    rightRoof = glm::scale(rightRoof, glm::vec3(2.65f, 0.20f, 4.25f));
    drawPart(shader, rightRoof, roofMain);

    // Front and back roof fascia
    for (float z : {-2.15f, 2.15f})
    {
        glm::mat4 left = glm::translate(
            glm::mat4(1), p + glm::vec3(-1.02f, 3.55f, z));

        left = glm::rotate(left, glm::radians(34.0f),
            glm::vec3(0, 0, 1));
        left = glm::scale(left, glm::vec3(2.65f, 0.28f, 0.16f));
        drawPart(shader, left, roofEdge);

        glm::mat4 right = glm::translate(
            glm::mat4(1), p + glm::vec3(1.02f, 3.55f, z));

        right = glm::rotate(right, glm::radians(-34.0f),
            glm::vec3(0, 0, 1));
        right = glm::scale(right, glm::vec3(2.65f, 0.28f, 0.16f));
        drawPart(shader, right, roofEdge);
    }

    // Ridge beam
    DrawCube(shader,
        glm::translate(glm::mat4(1.0f),
            p + glm::vec3(0.0f, 4.28f, 0.0f)) *
        glm::scale(glm::mat4(1.0f),
            glm::vec3(0.30f, 0.25f, 4.45f)),
        roofEdge);

    DrawCube(shader,
        glm::translate(glm::mat4(1.0f),
            p + glm::vec3(0.0f, 4.42f, 0.0f)) *
        glm::scale(glm::mat4(1.0f),
            glm::vec3(0.12f, 0.08f, 4.30f)),
        roofHighlight);

    // Chimney
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(1.15f, 4.05f, -0.65f)) *
        glm::scale(glm::mat4(1), glm::vec3(0.48f, 1.15f, 0.48f)),
        glm::vec3(0.30f, 0.14f, 0.09f));

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(1.15f, 4.65f, -0.65f)) *
        glm::scale(glm::mat4(1), glm::vec3(0.68f, 0.15f, 0.68f)),
        wood);

    // Door frame
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.08f, 1.83f)) *
        glm::scale(glm::mat4(1), glm::vec3(1.22f, 2.12f, 0.14f)),
        wood);

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.08f, 1.94f)) *
        glm::scale(glm::mat4(1), glm::vec3(0.96f, 1.90f, 0.08f)),
        glm::vec3(0.34f, 0.14f, 0.045f));

    // Door panels
    for (float y : {0.55f, 1.05f, 1.55f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(0, y, 2.00f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.72f, 0.035f, 0.025f)),
            trim);
    }

    drawSphere(shader,
        p + glm::vec3(0.34f, 1.08f, 2.04f),
        glm::vec3(0.07f),
        glm::vec3(1.0f, 0.76f, 0.18f));

    // Windows
    for (float x : {-1.25f, 1.25f})
    {
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.05f, 1.86f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.95f, 1.15f, 0.14f)),
            wood);

        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.05f, 1.95f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.75f, 0.95f, 0.06f)),
            glass);

        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.05f, 2.00f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.055f, 0.95f, 0.035f)),
            trim);

        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 2.05f, 2.00f)) *
            glm::scale(glm::mat4(1), glm::vec3(0.78f, 0.055f, 0.035f)),
            trim);

        // Window flower box
        DrawCube(shader,
            glm::translate(glm::mat4(1), p + glm::vec3(x, 1.38f, 2.03f)) *
            glm::scale(glm::mat4(1), glm::vec3(1.0f, 0.20f, 0.28f)),
            wood);

        for (int i = -1; i <= 1; i++)
        {
            drawSphere(shader,
                p + glm::vec3(x + i * 0.24f, 1.56f, 2.12f),
                glm::vec3(0.13f, 0.16f, 0.13f),
                i % 2 == 0
                ? glm::vec3(0.90f, 0.10f, 0.12f)
                : glm::vec3(1.0f, 0.70f, 0.08f));
        }
    }

    // Porch floor
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.20f, 2.30f)) *
        glm::scale(glm::mat4(1), glm::vec3(3.5f, 0.24f, 1.0f)),
        glm::vec3(0.42f, 0.22f, 0.08f));

    // Porch columns
    for (float x : {-1.48f, 1.48f})
    {
        drawCylinder(shader,
            p + glm::vec3(x, 1.35f, 2.62f),
            0.10f, 2.15f, wood);
    }

    // Porch upper beam
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 2.45f, 2.62f)) *
        glm::scale(glm::mat4(1), glm::vec3(3.5f, 0.17f, 0.22f)),
        wood);

    // Porch railing
    for (float x : {-1.25f, -0.85f, 0.85f, 1.25f})
    {
        drawCylinder(shader,
            p + glm::vec3(x, 0.65f, 2.72f),
            0.045f, 0.75f, wood);
    }

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 1.00f, 2.72f)) *
        glm::scale(glm::mat4(1), glm::vec3(2.8f, 0.09f, 0.12f)),
        trim);

    // Front stairs
    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.24f, 2.95f)) *
        glm::scale(glm::mat4(1), glm::vec3(2.4f, 0.22f, 0.42f)),
        trim);

    DrawCube(shader,
        glm::translate(glm::mat4(1), p + glm::vec3(0, 0.12f, 3.25f)) *
        glm::scale(glm::mat4(1), glm::vec3(2.8f, 0.16f, 0.42f)),
        wood);

    // Garden bushes
    for (float x : {-2.25f, 2.25f})
    {
        drawSphere(shader,
            p + glm::vec3(x, 0.55f, 2.0f),
            glm::vec3(0.40f, 0.48f, 0.40f),
            glm::vec3(0.04f, 0.32f, 0.08f));
    }

    // Porch lamps
    for (float x : {-1.40f, 1.40f})
    {
        drawCylinder(shader,
            p + glm::vec3(x, 2.20f, 2.72f),
            0.06f, 0.22f, wood);

        drawSphere(shader,
            p + glm::vec3(x, 2.38f, 2.72f),
            glm::vec3(0.13f),
            lampOn
            ? glm::vec3(1.0f, 0.83f, 0.18f)
            : glm::vec3(0.48f, 0.32f, 0.08f));
    }
}
