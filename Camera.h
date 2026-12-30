#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    float Yaw;
    float Pitch;
    float MovementSpeed;
    float Sensitivity;
    float Zoom;

    Camera(glm::vec3 position = glm::vec3(0, 0, 3));

    glm::mat4 GetViewMatrix();

    void ProcessKeyboard(char direction, float deltaTime);

    void ProcessMouseMovement(
        float xoffset,
        float yoffset
    );

    void SetPose(
        const glm::vec3& position,
        float yaw,
        float pitch
    );

private:
    void updateCameraVectors();
};