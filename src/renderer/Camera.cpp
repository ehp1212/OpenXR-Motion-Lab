#include "renderer/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

Camera::Camera() = default;

glm::mat4 Camera::GetViewMatrix() const
{
    return glm::lookAt(position_, target_, up_);
}

glm::mat4 Camera::GetProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(
        glm::radians(fovDegrees),
        aspectRatio,
        nearPlane,
        farPlane
    );
}

void Camera::SetPosition(const glm::vec3& position)
{
    position_ = position;
}

void Camera::SetTarget(const glm::vec3& target)
{
    target_ = target;
}

const glm::vec3& Camera::GetPosition() const
{
    return position_;
}

const glm::vec3& Camera::GetTarget() const
{
    return target_;
}