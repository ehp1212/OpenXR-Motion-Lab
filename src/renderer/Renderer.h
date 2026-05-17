#pragma once

#include <array>
#include <glm/glm.hpp>

#include "renderer/Shader.h"

class Scene;
struct ModelInstance;

class Renderer {
public:
    Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void Render(
        const Scene& scene,
        int framebufferWidth,
        int framebufferHeight,
        const std::array<float, 4>& clearColor
    );

private:
    Shader modelShader_{};

    static glm::mat4 BuildModelMatrix(const ModelInstance& instance);
};

