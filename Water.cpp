
#include "Water.h"

#include <cmath>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>

Water::Water()
    : VAO(0),
    VBO(0),
    gridSize(80),
    size(120.0f)
{
    generate();
}

void Water::generate()
{
    vertices.clear();

    const float step = size / static_cast<float>(gridSize);
    const float waterHeight = 15.0f;

    // Generate a smooth water surface
    for (int z = 0; z < gridSize; ++z)
    {
        for (int x = 0; x < gridSize; ++x)
        {
            const float xPos =
                (x - gridSize / 2.0f) * step;

            const float zPos =
                (z - gridSize / 2.0f) * step;

            // Triangle 1
            vertices.insert(vertices.end(),
                {
                    xPos, waterHeight, zPos,
                    0.0f, 1.0f, 0.0f,

                    xPos + step, waterHeight, zPos,
                    0.0f, 1.0f, 0.0f,

                    xPos, waterHeight, zPos + step,
                    0.0f, 1.0f, 0.0f
                });

            // Triangle 2
            vertices.insert(vertices.end(),
                {
                    xPos + step, waterHeight, zPos,
                    0.0f, 1.0f, 0.0f,

                    xPos + step, waterHeight, zPos + step,
                    0.0f, 1.0f, 0.0f,

                    xPos, waterHeight, zPos + step,
                    0.0f, 1.0f, 0.0f
                });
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

    // Position attribute
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Normal attribute
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Water::Draw(Shader& shader, float time)
{
    // Water appearance
    shader.setVec3(
        "objectColor",
        glm::vec3(0.10f, 0.48f, 0.68f)
    );

    shader.setFloat("alpha", 0.20f);

    shader.setFloat("time", time);

    shader.setInt("isWater", 1);

    // Very gentle surface movement
    const float offsetY =
        sinf(time * 0.7f) * 0.08f;

    glm::mat4 model(1.0f);

    model = glm::translate(
        model,
        glm::vec3(0.0f, offsetY, 0.0f)
    );

    shader.setMat4("model", model);

    glBindVertexArray(VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        static_cast<GLsizei>(vertices.size() / 6)
    );

    glBindVertexArray(0);
}
