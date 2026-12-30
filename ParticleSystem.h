#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>

#include <vector>

class Shader;

class ParticleSystem
{
private:
    struct Particle
    {
        glm::vec3 position;
        float speed;
        float size;
        float phase;
    };

    GLuint VAO;
    GLuint VBO;

    std::vector<Particle> particles;

    void BuildParticles();

public:
    ParticleSystem();
    ~ParticleSystem();

    ParticleSystem(const ParticleSystem&) = delete;
    ParticleSystem& operator=(const ParticleSystem&) = delete;

    void Draw(
        Shader& shader,
        float time
    );

    void Shutdown();
};