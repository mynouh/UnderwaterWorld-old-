
#include "ParticleSystem.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <random>

ParticleSystem::ParticleSystem()
    : VAO(0), VBO(0)
{
    BuildParticles();

    const float vertices[] =
    {
        // Top pyramid
         0.0f,  1.0f,  0.0f,   0.0f,  0.0f,  1.0f,
        -1.0f,  0.0f,  0.0f,   0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,

         0.0f,  1.0f,  0.0f,   0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,
         1.0f,  0.0f,  0.0f,   0.0f,  0.0f,  1.0f,

         0.0f,  1.0f,  0.0f,   0.0f,  0.0f,  1.0f,
         1.0f,  0.0f,  0.0f,   0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,-1.0f,   0.0f,  0.0f,  1.0f,

         0.0f,  1.0f,  0.0f,   0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,-1.0f,   0.0f,  0.0f,  1.0f,
        -1.0f,  0.0f,  0.0f,   0.0f,  0.0f,  1.0f,

        // Bottom pyramid
         0.0f, -1.0f,  0.0f,   0.0f,  0.0f, -1.0f,
         0.0f,  0.0f,  1.0f,   0.0f,  0.0f, -1.0f,
        -1.0f,  0.0f,  0.0f,   0.0f,  0.0f, -1.0f,

         0.0f, -1.0f,  0.0f,   0.0f,  0.0f, -1.0f,
         1.0f,  0.0f,  0.0f,   0.0f,  0.0f, -1.0f,
         0.0f,  0.0f,  1.0f,   0.0f,  0.0f, -1.0f,

         0.0f, -1.0f,  0.0f,   0.0f,  0.0f, -1.0f,
         0.0f,  0.0f,-1.0f,   0.0f,  0.0f, -1.0f,
         1.0f,  0.0f,  0.0f,   0.0f,  0.0f, -1.0f,

         0.0f, -1.0f,  0.0f,   0.0f,  0.0f, -1.0f,
        -1.0f,  0.0f,  0.0f,   0.0f,  0.0f, -1.0f,
         0.0f,  0.0f,-1.0f,   0.0f,  0.0f, -1.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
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

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

ParticleSystem::~ParticleSystem()
{
    Shutdown();
}

void ParticleSystem::BuildParticles()
{
    particles.clear();

    std::mt19937 generator(12345);

    std::uniform_real_distribution<float> positionX(-45.0f, 45.0f);
    std::uniform_real_distribution<float> positionZ(-45.0f, 45.0f);
    std::uniform_real_distribution<float> positionY(0.2f, 4.8f);
    std::uniform_real_distribution<float> speedRange(0.45f, 1.15f);
    std::uniform_real_distribution<float> sizeRange(0.045f, 0.095f);
    std::uniform_real_distribution<float> phaseRange(0.0f, 6.28f);

    const int PARTICLE_COUNT = 180;

    for (int i = 0; i < PARTICLE_COUNT; ++i)
    {
        Particle p;

        p.position.x = positionX(generator);
        p.position.y = positionY(generator);
        p.position.z = positionZ(generator);

        p.speed = speedRange(generator);
        p.size = sizeRange(generator);
        p.phase = phaseRange(generator);

        particles.push_back(p);
    }
}

void ParticleSystem::Draw(Shader& shader, float time)
{
    if (VAO == 0)
        return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    shader.use();

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);

    shader.setFloat("alpha", 0.85f);

    shader.setVec3(
        "objectColor",
        glm::vec3(0.55f, 0.88f, 1.0f)
    );

    glBindVertexArray(VAO);

    for (const Particle& p : particles)
    {
        float y = std::fmod(
            p.position.y + time * p.speed + p.phase,
            5.5f
        );

        float driftX =
            std::sin(time * 1.2f + p.phase) * 0.25f;

        float driftZ =
            std::cos(time * 0.9f + p.phase) * 0.25f;

        glm::vec3 position(
            p.position.x + driftX,
            y,
            p.position.z + driftZ
        );

        glm::mat4 model(1.0f);

        model = glm::translate(model, position);

        model = glm::scale(
            model,
            glm::vec3(p.size)
        );

        shader.setMat4("model", model);

        glDrawArrays(GL_TRIANGLES, 0, 24);
    }

    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    shader.setFloat("alpha", 1.0f);
}

void ParticleSystem::Shutdown()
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
}
