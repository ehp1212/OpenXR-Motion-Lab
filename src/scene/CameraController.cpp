#include "CameraController.h"

#include <algorithm>
#include <cmath>

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include "renderer/Camera.h"

void CameraController::Update(GLFWwindow* window, Camera& camera, float deltaTime) {
    if (!initialized_) {
        InitializeFromCamera(camera);
        initialized_ = true;
    }

    const bool rightMouseDown =
        glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;

    double mouseX = 0.0;
    double mouseY = 0.0;

    glfwGetCursorPos(window, &mouseX, &mouseY);

    if (rightMouseDown && !wasRightMouseDown_) {
        lastMouseX_ = mouseX;
        lastMouseY_ = mouseY;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    if (!rightMouseDown && wasRightMouseDown_)
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }

    wasRightMouseDown_ = rightMouseDown;

    if (!rightMouseDown)
    {
        return;
    }

    const double deltaMouseX = mouseX - lastMouseX_;
    const double deltaMouseY = mouseY - lastMouseY_;

    lastMouseX_ = mouseX;
    lastMouseY_ = mouseY;

    yaw_ += static_cast<float>(deltaMouseX) * mouseSensitivity;
    pitch_ -= static_cast<float>(deltaMouseY) * mouseSensitivity;

    const float pitchLimit = glm::radians(89.0f);
    pitch_ = std::clamp(pitch_, -pitchLimit, pitchLimit);

    glm::vec3 forward{
        std::cos(pitch_) * std::cos(yaw_),
        std::sin(pitch_),
        std::cos(pitch_) * std::sin(yaw_)
    };

    forward = glm::normalize(forward);

    const glm::vec3 worldUp{0.0f, 1.0f, 0.0f};
    const glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
    const glm::vec3 up = glm::normalize(glm::cross(right, forward));

    glm::vec3 position = camera.GetPosition();

    const float speed = moveSpeed * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        position += forward * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        position -= forward * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        position += right * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        position -= right * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        position += up * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        position -= up * speed;
    }

    camera.SetPosition(position);
    camera.SetTarget(position + forward);
}

void CameraController::InitializeFromCamera(const Camera& camera)
{
    glm::vec3 direction = camera.GetTarget() - camera.GetPosition();

    if (glm::length(direction) < 0.0001f)
    {
        direction = glm::vec3(0.0f, 0.0f, -1.0f);
    }

    direction = glm::normalize(direction);

    yaw_ = std::atan2(direction.z, direction.x);
    pitch_ = std::asin(direction.y);
}