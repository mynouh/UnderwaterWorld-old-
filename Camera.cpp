#include "Camera.h"

#include <algorithm>
#include <cmath>

Camera::Camera(glm::vec3 position)
{
    Position = position;

    WorldUp = glm::vec3(0, 1, 0);

    Yaw = -90.0f;
    Pitch = 0.0f;

    MovementSpeed = 7.0f;
    Sensitivity = 0.12f;
    Zoom = 65.0f;

    updateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix()
{
    return glm::lookAt(
        Position,
        Position + Front,
        Up
    );
}

void Camera::ProcessKeyboard(
    char direction,
    float deltaTime
)
{
    float velocity = MovementSpeed * deltaTime;

    if (direction == 'W')
        Position += Front * velocity;

    if (direction == 'S')
        Position -= Front * velocity;

    if (direction == 'A')
        Position -= Right * velocity;

    if (direction == 'D')
        Position += Right * velocity;

    if (direction == ' ')
        Position += WorldUp * velocity;

    if (direction == 'C')
        Position -= WorldUp * velocity;
}

void Camera::ProcessMouseMovement(
    float xoffset,
    float yoffset
)
{
    Yaw += xoffset * Sensitivity;
    Pitch += yoffset * Sensitivity;

    Pitch = std::max(
        -85.0f,
        std::min(85.0f, Pitch)
    );

    updateCameraVectors();
}

void Camera::SetPose(
    const glm::vec3& position,
    float yaw,
    float pitch
)
{
    Position = position;
    Yaw = yaw;
    Pitch = pitch;

    updateCameraVectors();
}

void Camera::updateCameraVectors()
{
    glm::vec3 front;

    front.x =
        cos(glm::radians(Yaw)) *
        cos(glm::radians(Pitch));

    front.y = sin(glm::radians(Pitch));

    front.z =
        sin(glm::radians(Yaw)) *
        cos(glm::radians(Pitch));

    Front = glm::normalize(front);

    Right = glm::normalize(
        glm::cross(Front, WorldUp)
    );

    Up = glm::normalize(
        glm::cross(Right, Front)
    );
}