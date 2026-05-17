#pragma once

class GLFWwindow;
class Camera;

class CameraController {
public:
    void Update(GLFWwindow* window, Camera& camera, float deltaTime);

    float moveSpeed = 3.0f;
    float mouseSensitivity = 0.0025f;

private:
    bool initialized_ = false;
    bool wasRightMouseDown_ = false;

    double lastMouseX_ = 0.0;
    double lastMouseY_ = 0.0;

    float yaw_ = 0.0f;
    float pitch_ = 0.0f;

    void InitializeFromCamera(const Camera& camera);
};

