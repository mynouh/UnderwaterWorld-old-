
#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct DirectionalLight
{
    glm::vec3 direction;
    glm::vec3 color;
    float intensity;
};

struct AmbientLight
{
    glm::vec3 color;
    float intensity;
};

class Lighting
{
public:

    DirectionalLight sun;
    AmbientLight ambient;

    Lighting()
    {
        // Soft underwater sunlight
        sun.direction = glm::normalize(
            glm::vec3(-0.35f, -0.82f, 0.42f)
        );

        // Balanced underwater sunlight
        sun.color = glm::vec3(
            0.90f,
            0.94f,
            1.0f
        );

        sun.intensity = 1.15f;

        // Balanced ocean ambient illumination
        ambient.color = glm::vec3(
            0.38f,
            0.49f,
            0.56f
        );

        ambient.intensity = 0.82f;
    }
};
