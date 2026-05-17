#include "editor/EditorUI.h"

#include <string>

#include <GLFW/glfw3.h>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include "imgui.h"

#include "scene/Scene.h"
#include "scene/ModelInstance.h"
#include "renderer/Renderer.h"
#include "renderer/Model.h"
#include "renderer/Camera.h"

EditorViewport EditorUI::Draw(
    GLFWwindow* window,
    Scene& scene,
    Renderer& renderer,
    const std::unique_ptr<Model>& model,
    std::array<float, 4>& clearColor,
    ImGuizmo::OPERATION& gizmoOperation,
    ImGuizmo::MODE& gizmoMode,
    bool& showDemoWindow
)
{
    ImGuiIO& io = ImGui::GetIO();

    const float displayWidth = io.DisplaySize.x;
    const float displayHeight = io.DisplaySize.y;

    const float sceneWidth = displayWidth - rightPanelWidth_;

    EditorViewport viewport{};
    viewport.imguiX = 0.0f;
    viewport.imguiY = 0.0f;
    viewport.imguiWidth = sceneWidth;
    viewport.imguiHeight = displayHeight;

    viewport.framebufferX = 0;
    viewport.framebufferY = 0;
    viewport.framebufferWidth = static_cast<int>(sceneWidth * io.DisplayFramebufferScale.x);
    viewport.framebufferHeight = static_cast<int>(displayHeight * io.DisplayFramebufferScale.y);

    DrawMainMenu(window, showDemoWindow);
    DrawLeftOverlay();
    DrawRightPanel(scene, renderer, model, clearColor, gizmoOperation, gizmoMode);

    if (showDemoWindow)
    {
        ImGui::ShowDemoWindow(&showDemoWindow);
    }

    return viewport;
}

void EditorUI::DrawMainMenu(
    GLFWwindow* window,
    bool& showDemoWindow
)
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Open"))
            {
            }

            if (ImGui::MenuItem("Save"))
            {
            }

            if (ImGui::MenuItem("Exit"))
            {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("View"))
        {
            ImGui::MenuItem("ImGui Demo", nullptr, &showDemoWindow);
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

void EditorUI::DrawLeftOverlay()
{
    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNav;

    ImGui::SetNextWindowPos(ImVec2(12.0f, 32.0f), ImGuiCond_Always);

    ImGui::Begin("Scene Overlay", nullptr, flags);

    ImGui::Text("Scene View");
    ImGui::Separator();
    ImGui::Text("RMB + Mouse: Look");
    ImGui::Text("WASD: Move");
    ImGui::Text("Q / E: Down / Up");

    ImGui::End();
}

void EditorUI::DrawRightPanel(
    Scene& scene,
    Renderer& renderer,
    const std::unique_ptr<Model>& model,
    std::array<float, 4>& clearColor,
    ImGuizmo::OPERATION& gizmoOperation,
    ImGuizmo::MODE& gizmoMode
)
{
    ImGuiIO& io = ImGui::GetIO();

    const float displayWidth = io.DisplaySize.x;
    const float displayHeight = io.DisplaySize.y;

    ImGui::SetNextWindowPos(
        ImVec2(displayWidth - rightPanelWidth_, ImGui::GetFrameHeight()),
        ImGuiCond_Always
    );

    ImGui::SetNextWindowSize(
        ImVec2(rightPanelWidth_, displayHeight - ImGui::GetFrameHeight()),
        ImGuiCond_Always
    );

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("Editor", nullptr, flags);

    if (ImGui::CollapsingHeader("Project", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("openxr_motion_lab");
        ImGui::Text("OpenGL + ImGui + Assimp + ImGuizmo");
        ImGui::Text("Model loaded: %s", model && model->IsLoaded() ? "true" : "false");

        ImGui::ColorEdit3("Clear Color", clearColor.data());

        if (ImGui::Button("Reset Clear Color"))
        {
            clearColor = {0.10f, 0.10f, 0.12f, 1.00f};
        }

        ImGui::SameLine();

        if (ImGui::Button("Reset Selected"))
        {
            if (ModelInstance* selected = scene.GetSelectedModelInstance())
            {
                selected->position = glm::vec3(0.0f);
                selected->rotation = glm::identity<glm::quat>();
                selected->scale = glm::vec3(1.0f);
            }
        }
    }

    if (ImGui::CollapsingHeader("Scene Hierarchy", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSceneHierarchy(scene);
    }

    if (ImGui::CollapsingHeader("Inspector", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawInspector(scene);
    }

    if (ImGui::CollapsingHeader("Camera / Light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawCameraAndLight(scene);
    }

    if (ImGui::CollapsingHeader("Gizmo", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawGizmoSettings(gizmoOperation, gizmoMode);
    }

    if (ImGui::CollapsingHeader("Editor Visuals", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawEditorVisuals(renderer);
    }

    if (ImGui::CollapsingHeader("Stats", ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawStats();
    }

    ImGui::End();
}

void EditorUI::DrawSceneHierarchy(Scene& scene)
{
    auto& instances = scene.GetModelInstances();

    for (int i = 0; i < static_cast<int>(instances.size()); ++i)
    {
        const bool selected = scene.GetSelectedModelInstanceIndex() == i;
        const std::string label = "Model Instance " + std::to_string(i);

        if (ImGui::Selectable(label.c_str(), selected))
        {
            scene.SetSelectedModelInstanceIndex(i);
        }
    }
}

void EditorUI::DrawInspector(Scene& scene)
{
    ModelInstance* selectedInstance = scene.GetSelectedModelInstance();

    if (!selectedInstance)
    {
        ImGui::Text("No model instance selected.");
        return;
    }
    glm::vec3 eulerDegrees = glm::degrees(glm::eulerAngles(selectedInstance->rotation));

    ImGui::DragFloat3("Position", &selectedInstance->position.x, 0.01f);
    if (ImGui::DragFloat3("Rotation", &eulerDegrees.x, 0.5f))
    {
        selectedInstance->rotation = glm::quat(glm::radians(eulerDegrees));
    }

    ImGui::DragFloat3("Scale", &selectedInstance->scale.x, 0.01f, 0.01f, 10.0f);
    ImGui::ColorEdit3("Base Color", &selectedInstance->baseColor.x);
}

void EditorUI::DrawCameraAndLight(Scene& scene)
{
    Camera& camera = scene.GetCamera();

    glm::vec3 cameraPosition = camera.GetPosition();
    glm::vec3 cameraTarget = camera.GetTarget();

    if (ImGui::DragFloat3("Camera Position", &cameraPosition.x, 0.05f))
    {
        camera.SetPosition(cameraPosition);
    }

    if (ImGui::DragFloat3("Camera Target", &cameraTarget.x, 0.05f))
    {
        camera.SetTarget(cameraTarget);
    }

    ImGui::DragFloat("FOV", &camera.fovDegrees, 1.0f, 10.0f, 120.0f);

    ImGui::Separator();

    glm::vec3& lightDirection = scene.GetLightDirection();
    ImGui::DragFloat3("Light Direction", &lightDirection.x, 0.01f);
}

void EditorUI::DrawGizmoSettings(
    ImGuizmo::OPERATION& gizmoOperation,
    ImGuizmo::MODE& gizmoMode
)
{
    if (ImGui::RadioButton("Translate", gizmoOperation == ImGuizmo::TRANSLATE))
    {
        gizmoOperation = ImGuizmo::TRANSLATE;
    }

    if (ImGui::RadioButton("Rotate", gizmoOperation == ImGuizmo::ROTATE))
    {
        gizmoOperation = ImGuizmo::ROTATE;
    }

    if (ImGui::RadioButton("Scale", gizmoOperation == ImGuizmo::SCALE))
    {
        gizmoOperation = ImGuizmo::SCALE;
    }

    ImGui::Separator();

    if (ImGui::RadioButton("Local", gizmoMode == ImGuizmo::LOCAL))
    {
        gizmoMode = ImGuizmo::LOCAL;
    }

    if (ImGui::RadioButton("World", gizmoMode == ImGuizmo::WORLD))
    {
        gizmoMode = ImGuizmo::WORLD;
    }
}

void EditorUI::DrawEditorVisuals(Renderer& renderer)
{
    EditorPrimitiveSettings& settings = renderer.GetEditorPrimitiveSettings();

    ImGui::Checkbox("Show Grid", &settings.showGrid);
    ImGui::Checkbox("Infinite Grid", &settings.infiniteGrid);
    ImGui::DragFloat("Grid Half Size", &settings.gridHalfSize, 1.0f, 1.0f, 500.0f);
    ImGui::DragFloat("Grid Spacing", &settings.gridSpacing, 0.1f, 0.1f, 10.0f);

    ImGui::Separator();

    ImGui::Checkbox("Show Axis", &settings.showAxis);
    ImGui::DragFloat("Axis Length", &settings.axisLength, 0.1f, 0.1f, 100.0f);
    ImGui::DragFloat("Axis Line Width", &settings.axisLineWidth, 0.1f, 1.0f, 10.0f);
}

void EditorUI::DrawStats()
{
    ImGuiIO& io = ImGui::GetIO();

    ImGui::Text("FPS: %.1f", io.Framerate);
    ImGui::Text("Frame time: %.3f ms", 1000.0f / io.Framerate);

    ImGui::Separator();

    ImGui::Text("Future stats:");
    ImGui::BulletText("Draw calls");
    ImGui::BulletText("Triangle count");
    ImGui::BulletText("OpenXR headset pose");
    ImGui::BulletText("Controller pose");
    ImGui::BulletText("IK solver iterations");
    ImGui::BulletText("Skeleton bone count");
}