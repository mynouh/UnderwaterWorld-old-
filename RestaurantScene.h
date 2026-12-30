#pragma once

#include <GL/glew.h>
#include <cstddef>
#include <glm/glm.hpp>

#include "Shader.h"

// Person 2 scene module. Geometry is generated from OpenGL primitives at runtime.
// The caller owns the OpenGL context and the shared Shader instance.
class RestaurantScene
{
public:
    explicit RestaurantScene(const glm::vec3& worldPosition);
    ~RestaurantScene();

    RestaurantScene(const RestaurantScene&) = delete;
    RestaurantScene& operator=(const RestaurantScene&) = delete;

    void Update(float deltaTime);
    void ToggleDoor();
    void ToggleFan();

    bool IsDoorOpen() const;
    bool IsFanRunning() const;
    bool IsNearDoor(const glm::vec3& playerPosition, float distance = 4.0f) const;
    bool IsInSoundZone(const glm::vec3& playerPosition, float distance = 22.0f) const;
    bool CollidesWithPlayer(const glm::vec3& playerPosition, float playerRadius = 0.45f) const;
    float GetPlayerFloorHeight(float worldX, float worldZ, float terrainHeight) const;

    // Call once per frame before drawing the scene with the main shader.
    void UploadLights(Shader& shader) const;

    // Call during the depth-only pass. Transparent panes are intentionally omitted.
    void DrawShadow(Shader& depthShader);

    // Draw opaque geometry in the normal color pass.
    void DrawOpaque(Shader& shader);

    // Draw transparent panes after opaque geometry and water.
    void DrawTransparent(Shader& shader, const glm::vec3& cameraPosition);

    // Call before destroying the OpenGL context. Safe to call more than once.
    void Shutdown();

    glm::vec3 GetPosition() const;

private:
    struct Mesh
    {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
    };

    Mesh cubeMesh;
    Mesh signTextMesh;
    Mesh sphereMesh;
    Mesh cylinderMesh;
    Mesh coneMesh;

    glm::vec3 position;
    float doorAngle;
    float fanAngle;
    bool doorOpen;
    bool fanRunning;
    bool initialized;

    Mesh CreateMesh(const float* vertices, std::size_t floatCount);
    void BuildMeshes();

    glm::mat4 MakeModel(
        const glm::vec3& localPosition,
        const glm::vec3& scale,
        float rotationY = 0.0f,
        float rotationZ = 0.0f
    ) const;

    void DrawMesh(
        Shader& shader,
        const Mesh& mesh,
        const glm::mat4& model,
        const glm::vec3& color,
        bool depthPass = false,
        int materialPattern = 0
    ) const;

    void DrawCube(
        Shader& shader,
        const glm::vec3& localPosition,
        const glm::vec3& scale,
        const glm::vec3& color,
        float rotationY = 0.0f,
        float rotationZ = 0.0f,
        bool depthPass = false,
        int materialPattern = 0
    ) const;

    void DrawSphere(
        Shader& shader,
        const glm::vec3& localPosition,
        const glm::vec3& scale,
        const glm::vec3& color,
        bool depthPass = false,
        int materialPattern = 0
    ) const;

    void DrawCylinder(
        Shader& shader,
        const glm::vec3& localPosition,
        float radius,
        float height,
        const glm::vec3& color,
        bool depthPass = false,
        int materialPattern = 0
    ) const;

    void DrawCone(
        Shader& shader,
        const glm::vec3& localPosition,
        float radius,
        float height,
        const glm::vec3& color,
        bool depthPass = false,
        int materialPattern = 0
    ) const;

    void DrawDoor(Shader& shader, bool depthPass);
    void DrawFan(Shader& shader, bool depthPass);
    void DrawCrabEmblem(Shader& shader, bool depthPass);
    void DrawSignText(Shader& shader, bool depthPass);
    void DrawPlant(Shader& shader, const glm::vec3& localPosition, float height, bool depthPass);
    void DrawBench(Shader& shader, const glm::vec3& localPosition, bool depthPass);
    void DrawCommonScene(Shader& shader, bool depthPass);
};
