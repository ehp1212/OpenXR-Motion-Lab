#pragma once

#include <array>
#include <glm/glm.hpp>

#include "renderer/Shader.h"
#include "editor/EditorPrimitiveRenderer.h"

class Scene;
struct ModelInstance;

class Renderer
{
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

    void Render(
        const Scene& scene,
        int viewportX,
        int viewportY,
        int viewportWidth,
        int viewportHeight,
        const std::array<float, 4>& clearColor
    );

    EditorPrimitiveSettings& GetEditorPrimitiveSettings();
    const EditorPrimitiveSettings& GetEditorPrimitiveSettings() const;

private:
    Shader modelShader_{};
    EditorPrimitiveRenderer editorPrimitiveRenderer_{};
    EditorPrimitiveSettings editorPrimitiveSettings_{};

    static glm::mat4 BuildModelMatrix(const ModelInstance& instance);
};