#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
    Camera();

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix(float aspectRatio) const;

    void SetPosition(const glm::vec3& position);
    void SetTarget(const glm::vec3& target);

    const glm::vec3& GetPosition() const;
    const glm::vec3& GetTarget() const;

    float fovDegrees = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

private:
    glm::vec3 position_ = glm::vec3(0.0f, 1.5f, 5.0f);
    glm::vec3 target_ = glm::vec3(0.0f, 0.8f, 0.0f);
    glm::vec3 up_ = glm::vec3(0.0f, 1.0f, 0.0f);
};