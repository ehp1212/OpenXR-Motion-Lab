#pragma once

#include <array>
#include <memory>

#include "imgui.h"
#include "ImGuizmo.h"

class Scene;
class Renderer;
class Model;
struct GLFWwindow;

struct EditorViewport
{
    float imguiX = 0.0f;
    float imguiY = 0.0f;
    float imguiWidth = 1.0f;
    float imguiHeight = 1.0f;

    int framebufferX = 0;
    int framebufferY = 0;
    int framebufferWidth = 1;
    int framebufferHeight = 1;
};

class EditorUI
{
public:
    EditorViewport Draw(
        GLFWwindow* window,
        Scene& scene,
        Renderer& renderer,
        const std::unique_ptr<Model>& model,
        std::array<float, 4>& clearColor,
        ImGuizmo::OPERATION& gizmoOperation,
        ImGuizmo::MODE& gizmoMode,
        bool& showDemoWindow
    );

private:
    float rightPanelWidth_ = 380.0f;

    void DrawMainMenu(
        GLFWwindow* window,
        bool& showDemoWindow
    );

    void DrawLeftOverlay();

    void DrawRightPanel(
        Scene& scene,
        Renderer& renderer,
        const std::unique_ptr<Model>& model,
        std::array<float, 4>& clearColor,
        ImGuizmo::OPERATION& gizmoOperation,
        ImGuizmo::MODE& gizmoMode
    );

    void DrawSceneHierarchy(Scene& scene);
    void DrawInspector(Scene& scene);
    void DrawCameraAndLight(Scene& scene);
    void DrawGizmoSettings(
        ImGuizmo::OPERATION& gizmoOperation,
        ImGuizmo::MODE& gizmoMode
    );
    void DrawEditorVisuals(Renderer& renderer);
    void DrawStats();
};