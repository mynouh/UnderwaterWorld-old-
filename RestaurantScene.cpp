#include "RestaurantScene.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>

namespace
{
    const float PI = 3.14159265358979323846f;
    const int RESTAURANT_LIGHT_COUNT = 7;

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
    };

    void AppendVertex(std::vector<float>& data, const glm::vec3& p, const glm::vec3& n)
    {
        data.push_back(p.x);
        data.push_back(p.y);
        data.push_back(p.z);
        data.push_back(n.x);
        data.push_back(n.y);
        data.push_back(n.z);
    }

    void AppendTriangle(
        std::vector<float>& data,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& normal)
    {
        AppendVertex(data, a, normal);
        AppendVertex(data, b, normal);
        AppendVertex(data, c, normal);
    }

    void AppendQuad(
        std::vector<float>& data,
        const glm::vec3& a,
        const glm::vec3& b,
        const glm::vec3& c,
        const glm::vec3& d,
        const glm::vec3& normal)
    {
        AppendTriangle(data, a, b, c, normal);
        AppendTriangle(data, a, c, d, normal);
    }

    void AppendBox(
        std::vector<float>& data,
        const glm::vec3& center,
        const glm::vec3& size)
    {
        const float hx = size.x * 0.5f;
        const float hy = size.y * 0.5f;
        const float hz = size.z * 0.5f;
        const glm::vec3 a(center.x - hx, center.y - hy, center.z + hz);
        const glm::vec3 b(center.x + hx, center.y - hy, center.z + hz);
        const glm::vec3 c(center.x + hx, center.y + hy, center.z + hz);
        const glm::vec3 d(center.x - hx, center.y + hy, center.z + hz);
        const glm::vec3 e(center.x - hx, center.y - hy, center.z - hz);
        const glm::vec3 f(center.x + hx, center.y - hy, center.z - hz);
        const glm::vec3 g(center.x + hx, center.y + hy, center.z - hz);
        const glm::vec3 h(center.x - hx, center.y + hy, center.z - hz);
        AppendQuad(data, a, b, c, d, glm::vec3(0, 0, 1));
        AppendQuad(data, f, e, h, g, glm::vec3(0, 0, -1));
        AppendQuad(data, e, a, d, h, glm::vec3(-1, 0, 0));
        AppendQuad(data, b, f, g, c, glm::vec3(1, 0, 0));
        AppendQuad(data, d, c, g, h, glm::vec3(0, 1, 0));
        AppendQuad(data, e, f, b, a, glm::vec3(0, -1, 0));
    }

    bool CircleTouchesAabb(
        float x,
        float z,
        float radius,
        float minX,
        float maxX,
        float minZ,
        float maxZ)
    {
        const float closestX = (std::max)(minX, (std::min)(maxX, x));
        const float closestZ = (std::max)(minZ, (std::min)(maxZ, z));
        const float dx = x - closestX;
        const float dz = z - closestZ;
        return dx * dx + dz * dz < radius * radius;
    }

    const char** GetGlyph(char c)
    {
        static const char* K[7] = { "10001", "10010", "10100", "11000", "10100", "10010", "10001" };
        static const char* R[7] = { "11110", "10001", "10001", "11110", "10100", "10010", "10001" };
        static const char* U[7] = { "10001", "10001", "10001", "10001", "10001", "10001", "01110" };
        static const char* S[7] = { "01111", "10000", "10000", "01110", "00001", "00001", "11110" };
        static const char* T[7] = { "11111", "00100", "00100", "00100", "00100", "00100", "00100" };
        static const char* Y[7] = { "10001", "10001", "01010", "00100", "00100", "00100", "00100" };
        static const char* A[7] = { "01110", "10001", "10001", "11111", "10001", "10001", "10001" };
        static const char* B[7] = { "11110", "10001", "10001", "11110", "10001", "10001", "11110" };
        static const char* EMPTY[7] = { "00000", "00000", "00000", "00000", "00000", "00000", "00000" };

        switch (c)
        {
        case 'K': return K;
        case 'R': return R;
        case 'U': return U;
        case 'S': return S;
        case 'T': return T;
        case 'Y': return Y;
        case 'A': return A;
        case 'B': return B;
        case ' ': return EMPTY;
        default: return EMPTY;
        }
    }
}

RestaurantScene::RestaurantScene(const glm::vec3& worldPosition)
    : position(worldPosition),
    doorAngle(0.0f),
    fanAngle(0.0f),
    doorOpen(false),
    fanRunning(true),
    initialized(false)
{
    BuildMeshes();
}

RestaurantScene::~RestaurantScene()
{
    Shutdown();
}

RestaurantScene::Mesh RestaurantScene::CreateMesh(const float* vertices, std::size_t floatCount)
{
    Mesh mesh;
    if (vertices == nullptr || floatCount == 0 || (floatCount % 6) != 0)
        return mesh;

    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);

    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(floatCount * sizeof(float)),
        vertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    mesh.vertexCount = static_cast<GLsizei>(floatCount / 6);
    return mesh;
}

void RestaurantScene::BuildMeshes()
{
    std::vector<float> data;
    data.reserve(36 * 6);

    const float h = 0.5f;
    AppendQuad(data, glm::vec3(-h, -h, h), glm::vec3(h, -h, h), glm::vec3(h, h, h), glm::vec3(-h, h, h), glm::vec3(0, 0, 1));
    AppendQuad(data, glm::vec3(h, -h, -h), glm::vec3(-h, -h, -h), glm::vec3(-h, h, -h), glm::vec3(h, h, -h), glm::vec3(0, 0, -1));
    AppendQuad(data, glm::vec3(-h, -h, -h), glm::vec3(-h, -h, h), glm::vec3(-h, h, h), glm::vec3(-h, h, -h), glm::vec3(-1, 0, 0));
    AppendQuad(data, glm::vec3(h, -h, h), glm::vec3(h, -h, -h), glm::vec3(h, h, -h), glm::vec3(h, h, h), glm::vec3(1, 0, 0));
    AppendQuad(data, glm::vec3(-h, h, h), glm::vec3(h, h, h), glm::vec3(h, h, -h), glm::vec3(-h, h, -h), glm::vec3(0, 1, 0));
    AppendQuad(data, glm::vec3(-h, -h, -h), glm::vec3(h, -h, -h), glm::vec3(h, -h, h), glm::vec3(-h, -h, h), glm::vec3(0, -1, 0));
    cubeMesh = CreateMesh(data.data(), data.size());

    // Build all sign pixels into one mesh to avoid hundreds of per-frame draw calls.
    data.clear();
    const std::string signText = "KRUSTY KRAB";
    const float signStep = 0.105f;
    const float signAdvance = 0.64f;
    const float signWidth = signAdvance * static_cast<float>(signText.size() - 1) + 0.50f;
    const float signStartX = -0.5f * signWidth;
    for (std::size_t i = 0; i < signText.size(); ++i)
    {
        const char** rows = GetGlyph(signText[i]);
        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if (rows[row][col] != '1')
                    continue;
                const float x = signStartX + static_cast<float>(i) * signAdvance + static_cast<float>(col) * signStep;
                const float y = 7.48f + (3.0f - static_cast<float>(row)) * signStep;
                AppendBox(data, glm::vec3(x, y, 4.78f), glm::vec3(0.085f, 0.085f, 0.065f));
            }
        }
    }
    signTextMesh = CreateMesh(data.data(), data.size());

    data.clear();
    const int stacks = 16;
    const int slices = 24;
    for (int stack = 0; stack < stacks; ++stack)
    {
        const float v0 = static_cast<float>(stack) / stacks;
        const float v1 = static_cast<float>(stack + 1) / stacks;
        const float phi0 = PI * (v0 - 0.5f);
        const float phi1 = PI * (v1 - 0.5f);
        for (int slice = 0; slice < slices; ++slice)
        {
            const float u0 = static_cast<float>(slice) / slices;
            const float u1 = static_cast<float>(slice + 1) / slices;
            const float theta0 = 2.0f * PI * u0;
            const float theta1 = 2.0f * PI * u1;

            const glm::vec3 p00(std::cos(phi0) * std::cos(theta0), std::sin(phi0), std::cos(phi0) * std::sin(theta0));
            const glm::vec3 p10(std::cos(phi0) * std::cos(theta1), std::sin(phi0), std::cos(phi0) * std::sin(theta1));
            const glm::vec3 p11(std::cos(phi1) * std::cos(theta1), std::sin(phi1), std::cos(phi1) * std::sin(theta1));
            const glm::vec3 p01(std::cos(phi1) * std::cos(theta0), std::sin(phi1), std::cos(phi1) * std::sin(theta0));
            AppendVertex(data, p00, p00);
            AppendVertex(data, p10, p10);
            AppendVertex(data, p11, p11);
            AppendVertex(data, p00, p00);
            AppendVertex(data, p11, p11);
            AppendVertex(data, p01, p01);
        }
    }
    sphereMesh = CreateMesh(data.data(), data.size());

    data.clear();
    const int segments = 32;
    for (int i = 0; i < segments; ++i)
    {
        const float a0 = 2.0f * PI * static_cast<float>(i) / segments;
        const float a1 = 2.0f * PI * static_cast<float>(i + 1) / segments;
        const glm::vec3 b0(std::cos(a0), -0.5f, std::sin(a0));
        const glm::vec3 b1(std::cos(a1), -0.5f, std::sin(a1));
        const glm::vec3 t0(std::cos(a0), 0.5f, std::sin(a0));
        const glm::vec3 t1(std::cos(a1), 0.5f, std::sin(a1));
        const glm::vec3 n0(std::cos(a0), 0.0f, std::sin(a0));
        const glm::vec3 n1(std::cos(a1), 0.0f, std::sin(a1));
        AppendVertex(data, b0, n0); AppendVertex(data, b1, n1); AppendVertex(data, t1, n1);
        AppendVertex(data, b0, n0); AppendVertex(data, t1, n1); AppendVertex(data, t0, n0);
        AppendTriangle(data, glm::vec3(0, -0.5f, 0), b1, b0, glm::vec3(0, -1, 0));
        AppendTriangle(data, glm::vec3(0, 0.5f, 0), t0, t1, glm::vec3(0, 1, 0));
    }
    cylinderMesh = CreateMesh(data.data(), data.size());

    data.clear();
    for (int i = 0; i < segments; ++i)
    {
        const float a0 = 2.0f * PI * static_cast<float>(i) / segments;
        const float a1 = 2.0f * PI * static_cast<float>(i + 1) / segments;
        const glm::vec3 b0(std::cos(a0), -0.5f, std::sin(a0));
        const glm::vec3 b1(std::cos(a1), -0.5f, std::sin(a1));
        const glm::vec3 tip(0.0f, 0.5f, 0.0f);
        const glm::vec3 n0 = glm::normalize(glm::vec3(std::cos(a0), 1.0f, std::sin(a0)));
        const glm::vec3 n1 = glm::normalize(glm::vec3(std::cos(a1), 1.0f, std::sin(a1)));
        AppendVertex(data, b0, n0); AppendVertex(data, b1, n1); AppendVertex(data, tip, glm::normalize(n0 + n1));
        AppendTriangle(data, glm::vec3(0, -0.5f, 0), b1, b0, glm::vec3(0, -1, 0));
    }
    coneMesh = CreateMesh(data.data(), data.size());

    initialized = cubeMesh.vao != 0 && signTextMesh.vao != 0 && sphereMesh.vao != 0 && cylinderMesh.vao != 0 && coneMesh.vao != 0;
}

glm::mat4 RestaurantScene::MakeModel(
    const glm::vec3& localPosition,
    const glm::vec3& scale,
    float rotationY,
    float rotationZ) const
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, position + localPosition);
    if (rotationY != 0.0f)
        model = glm::rotate(model, rotationY, glm::vec3(0, 1, 0));
    if (rotationZ != 0.0f)
        model = glm::rotate(model, rotationZ, glm::vec3(0, 0, 1));
    model = glm::scale(model, scale);
    return model;
}

void RestaurantScene::DrawMesh(
    Shader& shader,
    const Mesh& mesh,
    const glm::mat4& model,
    const glm::vec3& color,
    bool depthPass,
    int materialPattern) const
{
    if (mesh.vao == 0 || mesh.vertexCount <= 0)
        return;

    shader.setMat4("model", model);
    if (!depthPass)
    {
        shader.setVec3("objectColor", color);
        shader.setInt("materialPattern", materialPattern);
        shader.setFloat("alpha", 1.0f);
    }

    glBindVertexArray(mesh.vao);
    glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
}

void RestaurantScene::DrawCube(Shader& shader, const glm::vec3& localPosition, const glm::vec3& scale, const glm::vec3& color, float rotationY, float rotationZ, bool depthPass, int materialPattern) const
{
    DrawMesh(shader, cubeMesh, MakeModel(localPosition, scale, rotationY, rotationZ), color, depthPass, materialPattern);
}

void RestaurantScene::DrawSphere(Shader& shader, const glm::vec3& localPosition, const glm::vec3& scale, const glm::vec3& color, bool depthPass, int materialPattern) const
{
    DrawMesh(shader, sphereMesh, MakeModel(localPosition, scale), color, depthPass, materialPattern);
}

void RestaurantScene::DrawCylinder(Shader& shader, const glm::vec3& localPosition, float radius, float height, const glm::vec3& color, bool depthPass, int materialPattern) const
{
    DrawMesh(shader, cylinderMesh, MakeModel(localPosition, glm::vec3(radius, height, radius)), color, depthPass, materialPattern);
}

void RestaurantScene::DrawCone(Shader& shader, const glm::vec3& localPosition, float radius, float height, const glm::vec3& color, bool depthPass, int materialPattern) const
{
    DrawMesh(shader, coneMesh, MakeModel(localPosition, glm::vec3(radius, height, radius)), color, depthPass, materialPattern);
}

void RestaurantScene::Update(float deltaTime)
{
    if (deltaTime < 0.0f)
        deltaTime = 0.0f;
    if (deltaTime > 0.05f)
        deltaTime = 0.05f;

    const float targetAngle = doorOpen ? glm::radians(-100.0f) : 0.0f;
    const float blend = (std::min)(1.0f, deltaTime * 6.0f);
    doorAngle += (targetAngle - doorAngle) * blend;

    if (fanRunning)
    {
        fanAngle += deltaTime * 5.5f;
        if (fanAngle > 2.0f * PI)
            fanAngle = std::fmod(fanAngle, 2.0f * PI);
    }
}

void RestaurantScene::ToggleDoor()
{
    doorOpen = !doorOpen;
}

void RestaurantScene::ToggleFan()
{
    fanRunning = !fanRunning;
}

bool RestaurantScene::IsDoorOpen() const { return doorOpen; }
bool RestaurantScene::IsFanRunning() const { return fanRunning; }

glm::vec3 RestaurantScene::GetPosition() const { return position; }

bool RestaurantScene::IsNearDoor(const glm::vec3& playerPosition, float distance) const
{
    const glm::vec2 delta(playerPosition.x - position.x, playerPosition.z - (position.z + 4.8f));
    return glm::dot(delta, delta) <= distance * distance;
}

bool RestaurantScene::IsInSoundZone(const glm::vec3& playerPosition, float distance) const
{
    const glm::vec2 delta(playerPosition.x - position.x, playerPosition.z - position.z);
    return glm::dot(delta, delta) <= distance * distance;
}

float RestaurantScene::GetPlayerFloorHeight(float worldX, float worldZ, float terrainHeight) const
{
    const float localX = worldX - position.x;
    const float localZ = worldZ - position.z;

    const bool insideRestaurant =
        std::abs(localX) <= 5.55f &&
        localZ >= -4.05f && localZ <= 4.05f;

    const bool onPlaza =
        std::abs(localX) <= 8.20f &&
        localZ >= -6.0f && localZ <= 14.0f;

    if (insideRestaurant || onPlaza)
        return position.y + 0.39f;

    return terrainHeight;
}

bool RestaurantScene::CollidesWithPlayer(const glm::vec3& playerPosition, float playerRadius) const
{
    const float x = playerPosition.x - position.x;
    const float z = playerPosition.z - position.z;

    // Building perimeter: leave a usable doorway in the middle of the front wall.
    if (CircleTouchesAabb(x, z, playerRadius, -5.95f, -1.35f, 4.05f, 4.55f)) return true;
    if (CircleTouchesAabb(x, z, playerRadius, 1.35f, 5.95f, 4.05f, 4.55f)) return true;
    if (CircleTouchesAabb(x, z, playerRadius, -5.95f, 5.95f, -4.55f, -4.05f)) return true;
    if (CircleTouchesAabb(x, z, playerRadius, -6.05f, -5.55f, -4.05f, 4.05f)) return true;
    if (CircleTouchesAabb(x, z, playerRadius, 5.55f, 6.05f, -4.05f, 4.05f)) return true;

    // Test the door leaf in its current animated position, whether opening or closing.
    const float hingeX = -1.12f;
    const float hingeZ = 4.32f;
    const float leafLength = 2.24f;
    const float endX = hingeX + std::cos(doorAngle) * leafLength;
    const float endZ = hingeZ - std::sin(doorAngle) * leafLength;
    const float segmentX = endX - hingeX;
    const float segmentZ = endZ - hingeZ;
    const float segmentLengthSquared = segmentX * segmentX + segmentZ * segmentZ;
    float t = 0.0f;
    if (segmentLengthSquared > 0.0001f)
    {
        t = ((x - hingeX) * segmentX + (z - hingeZ) * segmentZ) / segmentLengthSquared;
        t = (std::max)(0.0f, (std::min)(1.0f, t));
    }
    const float closestX = hingeX + t * segmentX;
    const float closestZ = hingeZ + t * segmentZ;
    const float doorDx = x - closestX;
    const float doorDz = z - closestZ;
    const float doorClearance = playerRadius + 0.16f;
    if (doorDx * doorDx + doorDz * doorDz < doorClearance * doorClearance)
        return true;

    // Interior kitchen counter and dining tables.
    if (CircleTouchesAabb(x, z, playerRadius, -3.7f, 3.7f, -3.65f, -2.65f)) return true;
    const float tableRadius = 1.08f + playerRadius;
    const float tableX[2] = { -3.15f, 3.15f };
    for (int i = 0; i < 2; ++i)
    {
        const float dx = x - tableX[i];
        const float dz = z - 0.55f;
        if (dx * dx + dz * dz < tableRadius * tableRadius)
            return true;
    }

    // Cashier counter near the left-front corner.
    if (CircleTouchesAabb(x, z, playerRadius, -5.25f, -3.75f, 1.55f, 3.05f)) return true;

    // Plaza benches and lamp posts.
    for (int side = -1; side <= 1; side += 2)
    {
        const float bx = static_cast<float>(side) * 7.0f;
        if (CircleTouchesAabb(x, z, playerRadius, bx - 1.25f, bx + 1.25f, 5.8f, 7.2f)) return true;
        const float lx = static_cast<float>(side) * 7.70f;
        for (int lampRow = 0; lampRow < 2; ++lampRow)
        {
            const float lampZ = (lampRow == 0) ? 1.0f : 9.0f;
            const float dx = x - lx;
            const float dz = z - lampZ;
            if (dx * dx + dz * dz < (0.32f + playerRadius) * (0.32f + playerRadius)) return true;
        }
    }

    return false;
}

void RestaurantScene::UploadLights(Shader& shader) const
{
    const glm::vec3 lightPositions[RESTAURANT_LIGHT_COUNT] =
    {
        position + glm::vec3(0.0f, 5.20f, -0.35f),
        position + glm::vec3(-4.15f, 4.55f, 0.60f),
        position + glm::vec3(4.15f, 4.55f, 0.60f),
        position + glm::vec3(-7.70f, 4.40f, 1.00f),
        position + glm::vec3(7.70f, 4.40f, 1.00f),
        position + glm::vec3(-7.70f, 4.40f, 9.00f),
        position + glm::vec3(7.70f, 4.40f, 9.00f)
    };

    const glm::vec3 lightColors[RESTAURANT_LIGHT_COUNT] =
    {
        glm::vec3(1.00f, 0.62f, 0.28f),
        glm::vec3(1.00f, 0.78f, 0.48f),
        glm::vec3(1.00f, 0.78f, 0.48f),
        glm::vec3(0.25f, 0.78f, 1.00f),
        glm::vec3(0.25f, 0.78f, 1.00f),
        glm::vec3(0.30f, 0.78f, 0.92f),
        glm::vec3(0.30f, 0.78f, 0.92f)
    };

    const float powers[RESTAURANT_LIGHT_COUNT] = { 2.2f, 1.5f, 1.5f, 1.0f, 1.0f, 0.85f, 0.85f };

    shader.setInt("restaurantLightCount", RESTAURANT_LIGHT_COUNT);
    for (int i = 0; i < RESTAURANT_LIGHT_COUNT; ++i)
    {
        const std::string index = std::to_string(i);
        shader.setVec3("restaurantLightPositions[" + index + "]", lightPositions[i]);
        shader.setVec3("restaurantLightColors[" + index + "]", lightColors[i]);
        shader.setFloat("restaurantLightPowers[" + index + "]", powers[i]);
    }
}

void RestaurantScene::DrawDoor(Shader& shader, bool depthPass)
{
    glm::mat4 hinge(1.0f);
    hinge = glm::translate(hinge, position + glm::vec3(-1.12f, 2.62f, 4.32f));
    hinge = glm::rotate(hinge, doorAngle, glm::vec3(0, 1, 0));
    hinge = glm::translate(hinge, glm::vec3(1.12f, 0.0f, 0.0f));
    glm::mat4 panel = glm::scale(hinge, glm::vec3(2.24f, 4.55f, 0.22f));
    DrawMesh(shader, cubeMesh, panel, glm::vec3(0.43f, 0.12f, 0.08f), depthPass);

    glm::mat4 knob = glm::translate(hinge, glm::vec3(0.82f, 0.0f, 0.18f));
    knob = glm::scale(knob, glm::vec3(0.16f, 0.16f, 0.10f));
    DrawMesh(shader, sphereMesh, knob, glm::vec3(0.98f, 0.72f, 0.26f), depthPass);

    glm::mat4 porthole = glm::translate(hinge, glm::vec3(0.0f, 1.25f, 0.16f));
    porthole = glm::scale(porthole, glm::vec3(0.72f, 0.72f, 0.10f));
    DrawMesh(shader, sphereMesh, porthole, glm::vec3(0.10f, 0.52f, 0.68f), depthPass);
}

void RestaurantScene::DrawFan(Shader& shader, bool depthPass)
{
    const glm::vec3 hubPosition(0.0f, 5.45f, -0.25f);
    DrawCylinder(shader, hubPosition, 0.12f, 0.55f, glm::vec3(0.35f, 0.20f, 0.11f), depthPass);
    DrawSphere(shader, hubPosition + glm::vec3(0.0f, -0.28f, 0.0f), glm::vec3(0.28f, 0.20f, 0.28f), glm::vec3(0.92f, 0.69f, 0.30f), depthPass);

    glm::mat4 fanBase(1.0f);
    fanBase = glm::translate(fanBase, position + hubPosition);
    fanBase = glm::rotate(fanBase, fanAngle, glm::vec3(0, 1, 0));

    for (int blade = 0; blade < 3; ++blade)
    {
        glm::mat4 model = glm::rotate(fanBase, glm::radians(120.0f * static_cast<float>(blade)), glm::vec3(0, 1, 0));
        model = glm::translate(model, glm::vec3(0.92f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.65f, 0.10f, 0.34f));
        DrawMesh(shader, cubeMesh, model, glm::vec3(0.82f, 0.29f, 0.12f), depthPass);
    }
}

void RestaurantScene::DrawCrabEmblem(Shader& shader, bool depthPass)
{
    DrawSphere(shader, glm::vec3(-5.10f, 6.10f, 4.55f), glm::vec3(0.72f, 0.50f, 0.20f), glm::vec3(0.68f, 0.10f, 0.08f), depthPass);
    DrawSphere(shader, glm::vec3(-5.42f, 6.48f, 4.58f), glm::vec3(0.12f, 0.28f, 0.12f), glm::vec3(0.68f, 0.10f, 0.08f), depthPass);
    DrawSphere(shader, glm::vec3(-4.78f, 6.48f, 4.58f), glm::vec3(0.12f, 0.28f, 0.12f), glm::vec3(0.68f, 0.10f, 0.08f), depthPass);
    DrawSphere(shader, glm::vec3(-5.42f, 6.65f, 4.68f), glm::vec3(0.13f, 0.13f, 0.10f), glm::vec3(1.0f, 0.92f, 0.64f), depthPass);
    DrawSphere(shader, glm::vec3(-4.78f, 6.65f, 4.68f), glm::vec3(0.13f, 0.13f, 0.10f), glm::vec3(1.0f, 0.92f, 0.64f), depthPass);
    DrawSphere(shader, glm::vec3(-5.68f, 6.13f, 4.63f), glm::vec3(0.30f, 0.24f, 0.14f), glm::vec3(0.85f, 0.16f, 0.08f), depthPass);
    DrawSphere(shader, glm::vec3(-4.52f, 6.13f, 4.63f), glm::vec3(0.30f, 0.24f, 0.14f), glm::vec3(0.85f, 0.16f, 0.08f), depthPass);
}

void RestaurantScene::DrawSignText(Shader& shader, bool depthPass)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, position);
    DrawMesh(shader, signTextMesh, model, glm::vec3(1.0f, 0.90f, 0.62f), depthPass);
}

void RestaurantScene::DrawPlant(Shader& shader, const glm::vec3& localPosition, float height, bool depthPass)
{
    DrawSphere(shader, localPosition + glm::vec3(0.0f, 0.20f, 0.0f), glm::vec3(0.72f, 0.30f, 0.70f), glm::vec3(0.29f, 0.24f, 0.17f), depthPass);
    DrawCylinder(shader, localPosition + glm::vec3(0.0f, height * 0.30f, 0.0f), 0.10f, height * 0.65f, glm::vec3(0.15f, 0.42f, 0.24f), depthPass);

    for (int leaf = 0; leaf < 5; ++leaf)
    {
        const float angle = 2.0f * PI * static_cast<float>(leaf) / 5.0f;
        const glm::vec3 offset(std::cos(angle) * 0.38f, height * 0.62f, std::sin(angle) * 0.38f);
        DrawSphere(shader, localPosition + offset, glm::vec3(0.22f, height * 0.22f, 0.16f),
            (leaf % 2 == 0) ? glm::vec3(0.10f, 0.55f, 0.31f) : glm::vec3(0.12f, 0.68f, 0.38f), depthPass);
    }
    DrawSphere(shader, localPosition + glm::vec3(0.0f, height * 0.82f, 0.0f), glm::vec3(0.34f, 0.34f, 0.34f), glm::vec3(0.80f, 0.33f, 0.24f), depthPass);
}

void RestaurantScene::DrawBench(Shader& shader, const glm::vec3& p, bool depthPass)
{
    const glm::vec3 wood(0.42f, 0.20f, 0.10f);
    DrawCube(shader, p + glm::vec3(0.0f, 0.75f, 0.0f), glm::vec3(2.35f, 0.18f, 0.72f), wood, 0, 0, depthPass);
    DrawCube(shader, p + glm::vec3(0.0f, 1.35f, -0.27f), glm::vec3(2.35f, 1.05f, 0.16f), wood, 0, 0, depthPass);
    for (int side = -1; side <= 1; side += 2)
    {
        const float x = static_cast<float>(side) * 0.90f;
        DrawCube(shader, p + glm::vec3(x, 0.38f, 0.0f), glm::vec3(0.18f, 0.76f, 0.52f), glm::vec3(0.24f, 0.30f, 0.32f), 0, 0, depthPass);
    }
}

void RestaurantScene::DrawCommonScene(Shader& shader, bool depthPass)
{
    const glm::vec3 wallColor(0.73f, 0.31f, 0.16f);
    const glm::vec3 trimColor(0.95f, 0.68f, 0.34f);
    const glm::vec3 roofColor(0.42f, 0.10f, 0.10f);
    const glm::vec3 woodColor(0.43f, 0.22f, 0.12f);
    const glm::vec3 metalColor(0.28f, 0.39f, 0.43f);

    // Raised square plaza and tiled approach.
    DrawCube(shader, glm::vec3(0.0f, 0.23f, 4.0f), glm::vec3(16.5f, 0.32f, 20.0f), glm::vec3(0.34f, 0.39f, 0.39f), 0, 0, depthPass, 2);
    DrawCube(shader, glm::vec3(0.0f, 0.36f, 4.0f), glm::vec3(16.0f, 0.06f, 19.5f), glm::vec3(0.47f, 0.50f, 0.44f), 0, 0, depthPass, 2);

    // Stone skirts make the raised plaza foundation meet uneven seabed terrain.
    const glm::vec3 foundationColor(0.25f, 0.31f, 0.33f);
    DrawCube(shader, glm::vec3(-8.08f, -0.40f, 4.0f), glm::vec3(0.34f, 0.94f, 19.7f), foundationColor, 0, 0, depthPass, 4);
    DrawCube(shader, glm::vec3(8.08f, -0.40f, 4.0f), glm::vec3(0.34f, 0.94f, 19.7f), foundationColor, 0, 0, depthPass, 4);
    DrawCube(shader, glm::vec3(0.0f, -0.40f, -5.82f), glm::vec3(16.2f, 0.94f, 0.34f), foundationColor, 0, 0, depthPass, 4);
    DrawCube(shader, glm::vec3(0.0f, -0.40f, 13.82f), glm::vec3(16.2f, 0.94f, 0.34f), foundationColor, 0, 0, depthPass, 4);

    for (int row = 0; row < 4; ++row)
    {
        for (int col = -2; col <= 2; ++col)
        {
            const float x = static_cast<float>(col) * 1.85f;
            const float z = 7.0f + static_cast<float>(row) * 2.0f;
            const glm::vec3 tileColor = ((row + col) % 2 == 0)
                ? glm::vec3(0.58f, 0.63f, 0.58f)
                : glm::vec3(0.50f, 0.56f, 0.54f);
            DrawCube(shader, glm::vec3(x, 0.355f, z), glm::vec3(1.72f, 0.07f, 1.86f), tileColor, 0, 0, depthPass, 2);
        }
    }

    // Restaurant floor, walls and front frame. The front centre stays open for the door.
    DrawCube(shader, glm::vec3(0.0f, 0.22f, 0.0f), glm::vec3(12.0f, 0.34f, 9.0f), glm::vec3(0.62f, 0.48f, 0.31f), 0, 0, depthPass, 2);
    DrawCube(shader, glm::vec3(0.0f, 3.325f, -4.30f), glm::vec3(12.0f, 6.45f, 0.38f), wallColor, 0, 0, depthPass, 4);
    DrawCube(shader, glm::vec3(-5.82f, 3.325f, 0.0f), glm::vec3(0.36f, 6.45f, 8.6f), wallColor, 0, 0, depthPass, 4);
    DrawCube(shader, glm::vec3(5.82f, 3.325f, 0.0f), glm::vec3(0.36f, 6.45f, 8.6f), wallColor, 0, 0, depthPass, 4);

    // Lower front wall is split into two sections so the doorway remains open at ground level.
    DrawCube(shader, glm::vec3(-3.65f, 0.86f, 4.28f), glm::vec3(4.70f, 1.15f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(3.65f, 0.86f, 4.28f), glm::vec3(4.70f, 1.15f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-3.65f, 1.59f, 4.28f), glm::vec3(4.70f, 0.32f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(3.65f, 1.59f, 4.28f), glm::vec3(4.70f, 0.32f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-3.65f, 4.99f, 4.28f), glm::vec3(4.70f, 0.52f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(3.65f, 4.99f, 4.28f), glm::vec3(4.70f, 0.52f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(0.0f, 5.07f, 4.28f), glm::vec3(2.70f, 0.36f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(0.0f, 5.85f, 4.28f), glm::vec3(12.0f, 1.20f, 0.42f), wallColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-5.70f, 3.30f, 4.28f), glm::vec3(0.60f, 5.00f, 0.48f), trimColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(5.70f, 3.30f, 4.28f), glm::vec3(0.60f, 5.00f, 0.48f), trimColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-1.42f, 3.28f, 4.28f), glm::vec3(0.34f, 4.90f, 0.48f), trimColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(1.42f, 3.28f, 4.28f), glm::vec3(0.34f, 4.90f, 0.48f), trimColor, 0, 0, depthPass);

    // Window frames around the front glass panes.
    for (int side = -1; side <= 1; side += 2)
    {
        const float cx = static_cast<float>(side) * 3.62f;
        DrawCube(shader, glm::vec3(cx, 1.83f, 4.32f), glm::vec3(3.05f, 0.16f, 0.20f), trimColor, 0, 0, depthPass);
        DrawCube(shader, glm::vec3(cx, 4.65f, 4.32f), glm::vec3(3.05f, 0.16f, 0.20f), trimColor, 0, 0, depthPass);
        DrawCube(shader, glm::vec3(cx - 1.45f, 3.24f, 4.32f), glm::vec3(0.16f, 2.70f, 0.20f), trimColor, 0, 0, depthPass);
        DrawCube(shader, glm::vec3(cx + 1.45f, 3.24f, 4.32f), glm::vec3(0.16f, 2.70f, 0.20f), trimColor, 0, 0, depthPass);
        DrawCube(shader, glm::vec3(cx, 3.24f, 4.34f), glm::vec3(0.10f, 2.58f, 0.20f), trimColor, 0, 0, depthPass);
    }

    // Roof, eaves and front sign.
    DrawCube(shader, glm::vec3(0.0f, 6.65f, 0.0f), glm::vec3(13.1f, 0.45f, 9.8f), roofColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-3.0f, 6.78f, 0.0f), glm::vec3(6.6f, 0.38f, 9.7f), glm::vec3(0.55f, 0.13f, 0.12f), 0, glm::radians(10.0f), depthPass);
    DrawCube(shader, glm::vec3(3.0f, 6.78f, 0.0f), glm::vec3(6.6f, 0.38f, 9.7f), glm::vec3(0.55f, 0.13f, 0.12f), 0, glm::radians(-10.0f), depthPass);
    DrawCube(shader, glm::vec3(0.0f, 7.42f, 4.52f), glm::vec3(8.35f, 1.35f, 0.34f), glm::vec3(0.27f, 0.08f, 0.07f), 0, 0, depthPass);
    DrawCube(shader, glm::vec3(0.0f, 8.12f, 4.52f), glm::vec3(8.55f, 0.12f, 0.42f), trimColor, 0, 0, depthPass);
    DrawCrabEmblem(shader, depthPass);
    DrawSignText(shader, depthPass);

    // Chimney and small decorative exhaust bubbles.
    DrawCylinder(shader, glm::vec3(4.55f, 7.72f, -2.85f), 0.60f, 2.20f, glm::vec3(0.34f, 0.29f, 0.27f), depthPass);
    DrawCylinder(shader, glm::vec3(4.55f, 8.86f, -2.85f), 0.72f, 0.20f, glm::vec3(0.20f, 0.24f, 0.26f), depthPass);
    DrawSphere(shader, glm::vec3(4.82f, 9.38f, -2.85f), glm::vec3(0.22f, 0.22f, 0.22f), glm::vec3(0.55f, 0.78f, 0.84f), depthPass);
    DrawSphere(shader, glm::vec3(4.30f, 9.72f, -2.78f), glm::vec3(0.15f, 0.15f, 0.15f), glm::vec3(0.62f, 0.83f, 0.87f), depthPass);

    // Entrance door and the interior details.
    DrawDoor(shader, depthPass);

    // Kitchen counter and tiled work surface.
    DrawCube(shader, glm::vec3(0.0f, 1.17f, -3.12f), glm::vec3(7.25f, 1.55f, 1.10f), glm::vec3(0.35f, 0.20f, 0.12f), 0, 0, depthPass, 1);
    DrawCube(shader, glm::vec3(0.0f, 1.98f, -3.12f), glm::vec3(7.45f, 0.18f, 1.20f), glm::vec3(0.65f, 0.65f, 0.57f), 0, 0, depthPass, 3);
    DrawCube(shader, glm::vec3(0.0f, 4.05f, -4.02f), glm::vec3(7.2f, 0.18f, 0.26f), woodColor, 0, 0, depthPass, 1);
    DrawCube(shader, glm::vec3(-2.0f, 4.48f, -4.02f), glm::vec3(0.15f, 0.95f, 0.18f), metalColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(2.0f, 4.48f, -4.02f), glm::vec3(0.15f, 0.95f, 0.18f), metalColor, 0, 0, depthPass);

    // Stove, burners and pots.
    DrawCube(shader, glm::vec3(-2.75f, 2.18f, -3.12f), glm::vec3(1.55f, 0.25f, 0.92f), metalColor, 0, 0, depthPass, 3);
    for (int burner = 0; burner < 2; ++burner)
        DrawCylinder(shader, glm::vec3(-3.10f + burner * 0.72f, 2.36f, -3.12f), 0.24f, 0.07f, glm::vec3(0.12f, 0.14f, 0.15f), depthPass);
    DrawCylinder(shader, glm::vec3(-2.72f, 2.72f, -3.10f), 0.34f, 0.56f, glm::vec3(0.57f, 0.60f, 0.59f), depthPass);
    DrawCylinder(shader, glm::vec3(-2.72f, 3.02f, -3.10f), 0.37f, 0.08f, glm::vec3(0.35f, 0.39f, 0.40f), depthPass);
    DrawCylinder(shader, glm::vec3(-2.72f, 3.09f, -3.10f), 0.08f, 0.13f, glm::vec3(0.22f, 0.25f, 0.26f), depthPass);

    // Sink, faucet and utensils.
    DrawCube(shader, glm::vec3(2.65f, 2.22f, -3.12f), glm::vec3(1.50f, 0.14f, 0.92f), glm::vec3(0.29f, 0.43f, 0.46f), 0, 0, depthPass);
    DrawCube(shader, glm::vec3(2.65f, 2.30f, -3.12f), glm::vec3(0.90f, 0.06f, 0.54f), glm::vec3(0.08f, 0.28f, 0.35f), 0, 0, depthPass);
    DrawCylinder(shader, glm::vec3(2.65f, 2.72f, -3.48f), 0.07f, 0.80f, metalColor, depthPass);
    DrawSphere(shader, glm::vec3(2.65f, 3.10f, -3.18f), glm::vec3(0.20f, 0.10f, 0.20f), metalColor, depthPass);

    // Storage shelves and colored jars.
    for (int shelf = 0; shelf < 2; ++shelf)
    {
        const float y = 3.25f + shelf * 0.85f;
        DrawCube(shader, glm::vec3(0.0f, y, -4.04f), glm::vec3(6.7f, 0.12f, 0.42f), woodColor, 0, 0, depthPass, 1);
        for (int jar = 0; jar < 5; ++jar)
        {
            const glm::vec3 jarColor = (jar % 3 == 0) ? glm::vec3(0.20f, 0.56f, 0.62f) : ((jar % 3 == 1) ? glm::vec3(0.80f, 0.42f, 0.16f) : glm::vec3(0.72f, 0.63f, 0.24f));
            DrawCylinder(shader, glm::vec3(-2.5f + jar * 1.25f, y + 0.28f, -3.98f), 0.18f, 0.44f, jarColor, depthPass);
        }
    }

    // Dining tables, pedestals, plates and chairs.
    for (int table = 0; table < 2; ++table)
    {
        const float x = (table == 0) ? -3.15f : 3.15f;
        DrawCylinder(shader, glm::vec3(x, 1.08f, 0.55f), 0.16f, 1.45f, metalColor, depthPass);
        DrawCylinder(shader, glm::vec3(x, 1.83f, 0.55f), 1.08f, 0.18f, woodColor, depthPass);
        DrawCylinder(shader, glm::vec3(x, 1.94f, 0.55f), 0.88f, 0.05f, glm::vec3(0.77f, 0.66f, 0.48f), depthPass);
        DrawSphere(shader, glm::vec3(x - 0.28f, 2.00f, 0.43f), glm::vec3(0.26f, 0.07f, 0.26f), glm::vec3(0.86f, 0.86f, 0.78f), depthPass);
        DrawSphere(shader, glm::vec3(x + 0.27f, 2.00f, 0.62f), glm::vec3(0.18f, 0.06f, 0.18f), glm::vec3(0.82f, 0.85f, 0.82f), depthPass);
        for (int side = -1; side <= 1; side += 2)
        {
            const float chairX = x + static_cast<float>(side) * 1.48f;
            DrawCube(shader, glm::vec3(chairX, 0.92f, 0.55f), glm::vec3(0.90f, 0.18f, 0.82f), glm::vec3(0.33f, 0.20f, 0.13f), 0, 0, depthPass, 1);
            DrawCube(shader, glm::vec3(chairX, 1.48f, 0.18f), glm::vec3(0.90f, 1.05f, 0.16f), glm::vec3(0.38f, 0.22f, 0.14f), 0, 0, depthPass, 1);
            DrawCube(shader, glm::vec3(chairX - 0.33f, 0.70f, 0.55f), glm::vec3(0.13f, 0.62f, 0.13f), metalColor, 0, 0, depthPass);
            DrawCube(shader, glm::vec3(chairX + 0.33f, 0.70f, 0.55f), glm::vec3(0.13f, 0.62f, 0.13f), metalColor, 0, 0, depthPass);
        }
    }

    // Cashier station, display and register.
    DrawCube(shader, glm::vec3(-4.48f, 1.25f, 2.25f), glm::vec3(1.75f, 1.50f, 1.05f), woodColor, 0, 0, depthPass, 1);
    DrawCube(shader, glm::vec3(-4.48f, 2.05f, 2.25f), glm::vec3(1.90f, 0.18f, 1.16f), trimColor, 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-4.48f, 2.42f, 2.05f), glm::vec3(0.66f, 0.42f, 0.42f), glm::vec3(0.12f, 0.23f, 0.26f), 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-4.48f, 2.69f, 2.00f), glm::vec3(0.62f, 0.06f, 0.35f), glm::vec3(0.25f, 0.75f, 0.70f), 0, 0, depthPass);
    DrawCube(shader, glm::vec3(-4.05f, 2.17f, 2.47f), glm::vec3(0.30f, 0.12f, 0.22f), glm::vec3(0.16f, 0.17f, 0.18f), 0, 0, depthPass);

    // Hanging ceiling lamps and fan.
    for (int lamp = -1; lamp <= 1; ++lamp)
    {
        const float x = static_cast<float>(lamp) * 3.8f;
        DrawCylinder(shader, glm::vec3(x, 5.95f, 0.3f), 0.045f, 0.70f, metalColor, depthPass);
        DrawSphere(shader, glm::vec3(x, 5.50f, 0.3f), glm::vec3(0.42f, 0.24f, 0.42f), glm::vec3(1.0f, 0.72f, 0.32f), depthPass);
    }
    DrawFan(shader, depthPass);

    // Plaza benches, planter beds, sea plants and lamp posts.
    for (int side = -1; side <= 1; side += 2)
    {
        const float x = static_cast<float>(side);
        DrawBench(shader, glm::vec3(x * 7.0f, 0.39f, 6.4f), depthPass);
        DrawPlant(shader, glm::vec3(x * 7.05f, 0.42f, -4.8f), 2.4f, depthPass);
        DrawPlant(shader, glm::vec3(x * 7.05f, 0.42f, 11.7f), 2.8f, depthPass);

        for (int lampRow = 0; lampRow < 2; ++lampRow)
        {
            const float lampZ = (lampRow == 0) ? 1.0f : 9.0f;
            DrawCylinder(shader, glm::vec3(x * 7.70f, 2.30f, lampZ), 0.13f, 4.0f, metalColor, depthPass);
            DrawSphere(shader, glm::vec3(x * 7.70f, 4.40f, lampZ), glm::vec3(0.40f, 0.48f, 0.40f), glm::vec3(0.30f, 0.77f, 0.92f), depthPass);
            DrawCylinder(shader, glm::vec3(x * 7.70f, 0.58f, lampZ), 0.46f, 0.35f, glm::vec3(0.23f, 0.28f, 0.27f), depthPass);
        }
    }

    DrawPlant(shader, glm::vec3(-6.0f, 0.42f, 1.2f), 2.0f, depthPass);
    DrawPlant(shader, glm::vec3(6.0f, 0.42f, 1.2f), 2.0f, depthPass);

    // Decorative round portholes on the side walls.
    for (int side = -1; side <= 1; side += 2)
    {
        const float x = static_cast<float>(side) * 6.02f;
        DrawSphere(shader, glm::vec3(x, 3.65f, -1.0f), glm::vec3(0.18f, 0.76f, 0.76f), trimColor, depthPass);
        DrawSphere(shader, glm::vec3(x + static_cast<float>(side) * 0.035f, 3.65f, -1.0f), glm::vec3(0.19f, 0.58f, 0.58f), glm::vec3(0.13f, 0.54f, 0.68f), depthPass);
    }
}

void RestaurantScene::DrawShadow(Shader& depthShader)
{
    if (!initialized)
        return;
    DrawCommonScene(depthShader, true);
}

void RestaurantScene::DrawOpaque(Shader& shader)
{
    if (!initialized)
        return;

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("isGlass", 0);
    shader.setInt("materialPattern", 0);
    shader.setFloat("alpha", 1.0f);
    DrawCommonScene(shader, false);
    shader.setInt("materialPattern", 0);
}

void RestaurantScene::DrawTransparent(Shader& shader, const glm::vec3& cameraPosition)
{
    if (!initialized)
        return;

    struct Pane
    {
        glm::mat4 model;
        glm::vec3 center;
        glm::vec3 color;
        float alpha;
    };

    // Two front panes stored on the stack; no per-frame heap allocation is needed.
    // The side walls in the current base project are solid, so no hidden side panes are emitted.
    std::array<Pane, 2> panes = { {
        { MakeModel(glm::vec3(-3.62f, 3.24f, 4.39f), glm::vec3(2.72f, 2.56f, 0.045f)), position + glm::vec3(-3.62f, 3.24f, 4.39f), glm::vec3(0.28f, 0.78f, 0.88f), 0.34f },
        { MakeModel(glm::vec3(3.62f, 3.24f, 4.39f), glm::vec3(2.72f, 2.56f, 0.045f)), position + glm::vec3(3.62f, 3.24f, 4.39f), glm::vec3(0.28f, 0.78f, 0.88f), 0.34f }
    } };

    std::sort(panes.begin(), panes.end(), [&cameraPosition](const Pane& a, const Pane& b)
        {
            const glm::vec3 da = a.center - cameraPosition;
            const glm::vec3 db = b.center - cameraPosition;
            return glm::dot(da, da) > glm::dot(db, db);
        });

    GLboolean previousDepthMask = GL_TRUE;
    const GLboolean wasBlendEnabled = glIsEnabled(GL_BLEND);
    GLint previousBlendSrcRGB = GL_ONE;
    GLint previousBlendDstRGB = GL_ZERO;
    GLint previousBlendSrcAlpha = GL_ONE;
    GLint previousBlendDstAlpha = GL_ZERO;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &previousDepthMask);
    glGetIntegerv(GL_BLEND_SRC_RGB, &previousBlendSrcRGB);
    glGetIntegerv(GL_BLEND_DST_RGB, &previousBlendDstRGB);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &previousBlendSrcAlpha);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &previousBlendDstAlpha);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    shader.setInt("isWater", 0);
    shader.setInt("isTerrain", 0);
    shader.setInt("materialPattern", 0);
    shader.setInt("isGlass", 1);
    for (std::size_t i = 0; i < panes.size(); ++i)
    {
        shader.setMat4("model", panes[i].model);
        shader.setVec3("objectColor", panes[i].color);
        shader.setFloat("alpha", panes[i].alpha);
        glBindVertexArray(cubeMesh.vao);
        glDrawArrays(GL_TRIANGLES, 0, cubeMesh.vertexCount);
    }

    shader.setFloat("alpha", 1.0f);
    shader.setInt("isGlass", 0);
    glDepthMask(previousDepthMask);
    glBlendFuncSeparate(
        static_cast<GLenum>(previousBlendSrcRGB),
        static_cast<GLenum>(previousBlendDstRGB),
        static_cast<GLenum>(previousBlendSrcAlpha),
        static_cast<GLenum>(previousBlendDstAlpha)
    );
    if (!wasBlendEnabled)
        glDisable(GL_BLEND);
    glBindVertexArray(0);
}

void RestaurantScene::Shutdown()
{
    const GLuint vaos[5] = { cubeMesh.vao, signTextMesh.vao, sphereMesh.vao, cylinderMesh.vao, coneMesh.vao };
    const GLuint vbos[5] = { cubeMesh.vbo, signTextMesh.vbo, sphereMesh.vbo, cylinderMesh.vbo, coneMesh.vbo };
    const bool hasOpenGLResources =
        cubeMesh.vao || signTextMesh.vao || sphereMesh.vao || cylinderMesh.vao || coneMesh.vao ||
        cubeMesh.vbo || signTextMesh.vbo || sphereMesh.vbo || cylinderMesh.vbo || coneMesh.vbo;

    if (hasOpenGLResources)
    {
        glDeleteVertexArrays(5, vaos);
        glDeleteBuffers(5, vbos);
    }

    cubeMesh = Mesh();
    signTextMesh = Mesh();
    sphereMesh = Mesh();
    cylinderMesh = Mesh();
    coneMesh = Mesh();
    initialized = false;
}
