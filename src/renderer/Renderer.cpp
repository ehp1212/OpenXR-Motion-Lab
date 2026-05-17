#include "Renderer.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include "scene/Scene.h"
#include "scene/ModelInstance.h"
#include "renderer/Model.h"
#include "renderer/Camera.h"

Renderer::Renderer() {
    glEnable(GL_DEPTH_TEST);
}

EditorPrimitiveSettings& Renderer::GetEditorPrimitiveSettings()
{
    return editorPrimitiveSettings_;
}

const EditorPrimitiveSettings& Renderer::GetEditorPrimitiveSettings() const
{
    return editorPrimitiveSettings_;
}

void Renderer::Render(
    const Scene& scene,
    int framebufferWidth,
    int framebufferHeight,
    const std::array<float, 4>& clearColor
)
{
    Render(scene, 0, 0, framebufferWidth, framebufferHeight, clearColor);
}

void Renderer::Render(
    const Scene& scene,
    int viewportX,
    int viewportY,
    int viewportWidth,
    int viewportHeight,
    const std::array<float, 4>& clearColor
)
{
    if (viewportWidth <= 0 || viewportHeight <= 0)
    {
        return;
    }

    glViewport(viewportX, viewportY, viewportWidth, viewportHeight);

    glClearColor(
        clearColor[0],
        clearColor[1],
        clearColor[2],
        clearColor[3]
    );

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const float aspectRatio =
        static_cast<float>(viewportWidth) / static_cast<float>(viewportHeight);

    const Camera& camera = scene.GetCamera();

    modelShader_.Use();
    modelShader_.SetMat4("uView", camera.GetViewMatrix());
    modelShader_.SetMat4("uProjection", camera.GetProjectionMatrix(aspectRatio));
    modelShader_.SetVec3("uLightDirection", scene.GetLightDirection());

    for (const ModelInstance& instance : scene.GetModelInstances())
    {
        if (!instance.model || !instance.model->IsLoaded())
        {
            continue;
        }

        const glm::mat4 modelMatrix = BuildModelMatrix(instance);

        modelShader_.SetMat4("uModel", modelMatrix);
        modelShader_.SetVec3("uBaseColor", instance.baseColor);

        instance.model->Draw(modelShader_);
    }

    editorPrimitiveRenderer_.Clear();

    const EditorPrimitiveSettings& settings = editorPrimitiveSettings_;

    if (settings.showGrid)
    {
        if (settings.infiniteGrid)
        {
            editorPrimitiveRenderer_.DrawInfiniteGrid(
                scene.GetCamera().GetPosition(),
                settings.gridHalfSize,
                settings.gridSpacing
            );
        }
        else
        {
            editorPrimitiveRenderer_.DrawGrid(
                settings.gridHalfSize,
                settings.gridSpacing
            );
        }
    }

    if (settings.showAxis)
    {
        editorPrimitiveRenderer_.DrawAxis(
            settings.axisLength,
            settings.axisLineWidth
        );
    }

    editorPrimitiveRenderer_.Render(
        scene.GetCamera(),
        viewportWidth,
        viewportHeight
    );
}

glm::mat4 Renderer::BuildModelMatrix(const ModelInstance& instance)
{
    const glm::mat4 translationMatrix =
        glm::translate(glm::mat4(1.0f), instance.position);

    const glm::mat4 rotationMatrix =
        glm::toMat4(instance.rotation);

    const glm::mat4 scaleMatrix =
        glm::scale(glm::mat4(1.0f), instance.scale);

    return translationMatrix * rotationMatrix * scaleMatrix;
}