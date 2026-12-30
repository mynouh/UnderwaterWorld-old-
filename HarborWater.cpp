
#include "HarborWater.h"
#include "Shader.h"

#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>

HarborWater::HarborWater(
    const glm::vec3& position,
    float width,
    float depth
)
    : VAO(0),
    VBO(0),
    position(position),
    width(width),
    depth(depth)
{
    BuildGeometry();
}

HarborWater::~HarborWater()
{
    Shutdown();
}

void HarborWater::BuildGeometry()
{
    std::vector<float> vertices;

    const int divisions = 40;

    float stepX = width / divisions;
    float stepZ = depth / divisions;

    for (int z = 0; z < divisions; ++z)
    {
        for (int x = 0; x < divisions; ++x)
        {
            float x0 = -width * 0.5f + x * stepX;
            float x1 = x0 + stepX;

            float z0 = -depth * 0.5f + z * stepZ;
            float z1 = z0 + stepZ;

            vertices.insert(vertices.end(), {
                x0, 0, z0, 0, 1, 0,
                x1, 0, z0, 0, 1, 0,
                x0, 0, z1, 0, 1, 0
                });

            vertices.insert(vertices.end(), {
                x1, 0, z0, 0, 1, 0,
                x1, 0, z1, 0, 1, 0,
                x0, 0, z1, 0, 1, 0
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

void HarborWater::Draw(
    Shader& shader,
    float time,
    GLuint reflectionTexture
)
{
    shader.setInt("isWater", 1);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);

    // ÊÝÚíá ÇáÇäÚßÇÓ áãíÇå ÇáãíäÇÁ ÝÞØ
    shader.setInt("useReflection", 1);

    shader.setVec3(
        "objectColor",
        glm::vec3(0.025f, 0.32f, 0.52f)
    );

    shader.setFloat("alpha", 0.82f);
    shader.setFloat("time", time);

    // ÑÈØ ÕæÑÉ ÇáÇäÚßÇÓ Úáì Texture Unit 2
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, reflectionTexture);

    shader.setInt("reflectionTexture", 2);

    float wave = sinf(time * 0.8f) * 0.06f;

    glm::mat4 model(1.0f);

    model = glm::translate(
        model,
        position + glm::vec3(0.0f, wave, 0.0f)
    );

    shader.setMat4("model", model);

    glBindVertexArray(VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        40 * 40 * 6
    );

    glBindVertexArray(0);

    // ÅÚÇÏÉ ÇáÞíã ÇáÇÝÊÑÇÖíÉ ÈÚÏ ÑÓã ãíÇå ÇáãíäÇÁ
    shader.setInt("useReflection", 0);
    shader.setInt("isWater", 0);
    shader.setFloat("alpha", 1.0f);

    glActiveTexture(GL_TEXTURE0);
}

void HarborWater::Shutdown()
{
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
