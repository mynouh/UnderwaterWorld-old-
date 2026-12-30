
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Shader.h"

class House
{
public:
    GLuint VAO;
    GLuint VBO;

    GLuint sphereVAO;
    GLuint sphereVBO;
    GLsizei sphereCount;

    GLuint cylinderVAO;
    GLuint cylinderVBO;
    GLsizei cylinderCount;

    GLuint coneVAO;
    GLuint coneVBO;
    GLsizei coneCount;

    // Special pineapple shell with front opening
    GLuint pineappleVAO;
    GLuint pineappleVBO;
    GLsizei pineappleCount;

    float doorAngle;
    bool doorOpen;
    bool lampOn;

    House();

    void Update(float deltaTime);

    void DrawCube(
        Shader& shader,
        glm::mat4 model,
        glm::vec3 color
    );

    void DrawPineappleHouse(
        Shader& shader,
        glm::vec3 position
    );

    void DrawRockHouse(
        Shader& shader,
        glm::vec3 position
    );

    void DrawHillHouse(
        Shader& shader,
        glm::vec3 position
    );

private:
    void buildCube();
    void buildSphere();
    void buildCylinder();
    void buildCone();

    void buildPineappleShell();

    void drawPart(
        Shader& shader,
        glm::mat4 model,
        glm::vec3 color
    );

    void drawSphere(
        Shader& shader,
        glm::vec3 position,
        glm::vec3 scale,
        glm::vec3 color
    );

    void drawCylinder(
        Shader& shader,
        glm::vec3 position,
        float radius,
        float height,
        glm::vec3 color
    );

    void drawCone(
        Shader& shader,
        glm::vec3 position,
        float radius,
        float height,
        glm::vec3 color
    );

    void drawPineappleShell(
        Shader& shader,
        glm::vec3 position,
        glm::vec3 scale,
        glm::vec3 color
    );
};
