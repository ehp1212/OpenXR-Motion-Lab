#include <iostream>
#include <memory>
#include <array>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "ImGuizmo.h"

#include "scene/Scene.h"
#include "renderer/Renderer.h"
#include "renderer/Model.h"
#include "renderer/Camera.h"
#include "scene/CameraController.h"

static void GlfwErrorCallback(int error, const char* description)
{
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

static glm::mat4 BuildTransformMatrix(const ModelInstance& instance)
{
    glm::mat4 matrix(1.0f);

    matrix = glm::translate(matrix, instance.position);

    matrix = glm::rotate(
        matrix,
        glm::radians(instance.rotation.x),
        glm::vec3(1.0f, 0.0f, 0.0f)
    );

    matrix = glm::rotate(
        matrix,
        glm::radians(instance.rotation.y),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    matrix = glm::rotate(
        matrix,
        glm::radians(instance.rotation.z),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    matrix = glm::scale(matrix, instance.scale);

    return matrix;
}

static void DrawSceneHierarchy(Scene& scene)
{
    ImGui::Begin("Scene Hierarchy");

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

    ImGui::End();
}

static void DrawInspector(Scene& scene)
{
    ImGui::Begin("Inspector");

    ModelInstance* selectedInstance = scene.GetSelectedModelInstance();

    if (selectedInstance)
    {
        ImGui::Text("Selected Model Instance");
        ImGui::Separator();

        ImGui::DragFloat3("Position", &selectedInstance->position.x, 0.01f);
        ImGui::DragFloat3("Rotation", &selectedInstance->rotation.x, 0.5f);
        ImGui::DragFloat3("Scale", &selectedInstance->scale.x, 0.01f, 0.01f, 10.0f);
        ImGui::ColorEdit3("Base Color", &selectedInstance->baseColor.x);
    }
    else
    {
        ImGui::Text("No model instance selected.");
    }

    ImGui::End();
}

static void DrawGizmoSettings(
    ImGuizmo::OPERATION& currentOperation,
    ImGuizmo::MODE& currentMode
)
{
    ImGui::Begin("Gizmo");

    if (ImGui::RadioButton("Translate", currentOperation == ImGuizmo::TRANSLATE))
    {
        currentOperation = ImGuizmo::TRANSLATE;
    }

    if (ImGui::RadioButton("Rotate", currentOperation == ImGuizmo::ROTATE))
    {
        currentOperation = ImGuizmo::ROTATE;
    }

    if (ImGui::RadioButton("Scale", currentOperation == ImGuizmo::SCALE))
    {
        currentOperation = ImGuizmo::SCALE;
    }

    ImGui::Separator();

    if (ImGui::RadioButton("Local", currentMode == ImGuizmo::LOCAL))
    {
        currentMode = ImGuizmo::LOCAL;
    }

    if (ImGui::RadioButton("World", currentMode == ImGuizmo::WORLD))
    {
        currentMode = ImGuizmo::WORLD;
    }

    ImGui::End();
}

static void DrawSelectedModelGuizmo(
    Scene& scene,
    ImGuizmo::OPERATION currentOperation,
    ImGuizmo::MODE currentMode
)
{
    ModelInstance* selectedInstance = scene.GetSelectedModelInstance();

    if (!selectedInstance)
    {
        return;
    }

    ImGuiIO& io = ImGui::GetIO();

    if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f)
    {
        return;
    }

    Camera& camera = scene.GetCamera();

    const float aspectRatio = io.DisplaySize.x / io.DisplaySize.y;

    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = camera.GetProjectionMatrix(aspectRatio);
    glm::mat4 modelMatrix = BuildTransformMatrix(*selectedInstance);

    ImGuizmo::SetOrthographic(false);

    // Draw the gizmo on top of the full application window.
    ImGuizmo::SetDrawlist(ImGui::GetForegroundDrawList());

    // ImGuizmo uses ImGui screen coordinates, not raw OpenGL framebuffer coordinates.
    ImGuizmo::SetRect(
        0.0f,
        0.0f,
        io.DisplaySize.x,
        io.DisplaySize.y
    );

    ImGuizmo::Manipulate(
        glm::value_ptr(view),
        glm::value_ptr(projection),
        currentOperation,
        currentMode,
        glm::value_ptr(modelMatrix)
    );

    if (ImGuizmo::IsUsing())
    {
        glm::vec3 translation;
        glm::vec3 rotation;
        glm::vec3 scale;

        ImGuizmo::DecomposeMatrixToComponents(
            glm::value_ptr(modelMatrix),
            glm::value_ptr(translation),
            glm::value_ptr(rotation),
            glm::value_ptr(scale)
        );

        selectedInstance->position = translation;
        selectedInstance->rotation = rotation;
        selectedInstance->scale = scale;
    }
}

int main()
{
    // ------------------------------------------------------------
    // 1. Initialize GLFW
    // ------------------------------------------------------------

    glfwSetErrorCallback(GlfwErrorCallback);

    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // ------------------------------------------------------------
    // 2. Create window and OpenGL context
    // ------------------------------------------------------------

    GLFWwindow* window = glfwCreateWindow(
        1280,
        720,
        "openxr_motion_lab",
        nullptr,
        nullptr
    );

    if (!window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // ------------------------------------------------------------
    // 3. Initialize GLAD
    // ------------------------------------------------------------

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "GPU Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // ------------------------------------------------------------
    // 4. Create scene, renderer, camera controller, and model
    // ------------------------------------------------------------

    Renderer renderer{};
    Scene scene{};
    CameraController cameraController{};

    std::unique_ptr<Model> model =
        std::make_unique<Model>("assets/models/sample.obj");

    ModelInstance& modelInstance = scene.AddModelInstance(model.get());

    modelInstance.position = glm::vec3(0.0f, 0.0f, 0.0f);
    modelInstance.rotation = glm::vec3(0.0f, 0.0f, 0.0f);
    modelInstance.scale = glm::vec3(1.0f, 1.0f, 1.0f);
    modelInstance.baseColor = glm::vec3(0.5f, 0.5f, 1.0f);

    scene.SetSelectedModelInstanceIndex(0);

    // ------------------------------------------------------------
    // 5. Initialize ImGui
    // ------------------------------------------------------------

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    const char* glslVersion = "#version 330";

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glslVersion);

    // ------------------------------------------------------------
    // 6. UI state
    // ------------------------------------------------------------

    bool showDemoWindow = false;
    bool showStatsWindow = true;
    bool showModelWindow = true;
    bool showSceneHierarchyWindow = true;
    bool showInspectorWindow = true;
    bool showGizmoWindow = true;
    bool showEditorVisualsWindow = true;

    ImGuizmo::OPERATION currentGizmoOperation = ImGuizmo::TRANSLATE;
    ImGuizmo::MODE currentGizmoMode = ImGuizmo::LOCAL;

    std::array<float, 4> clearColor{
        0.10f,
        0.10f,
        0.12f,
        1.00f
    };

    double lastTime = glfwGetTime();

    // ------------------------------------------------------------
    // 7. Main loop
    // ------------------------------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        // --------------------------------------------------------
        // 7-1. Poll platform events
        // --------------------------------------------------------

        glfwPollEvents();

        const double currentTime = glfwGetTime();
        const auto deltaTime = static_cast<float>(currentTime - lastTime);
        lastTime = currentTime;

        if (!ImGuizmo::IsUsing())
        {
            cameraController.Update(window, scene.GetCamera(), deltaTime);
        }

        // --------------------------------------------------------
        // 7-2. Start new ImGui frame
        // ------------------------------------------------------------

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGuizmo::BeginFrame();

        // --------------------------------------------------------
        // 7-3. Main menu bar
        // --------------------------------------------------------

        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("Open"))
                {
                    std::cout << "Open clicked\n";
                }

                if (ImGui::MenuItem("Save"))
                {
                    std::cout << "Save clicked\n";
                }

                if (ImGui::MenuItem("Exit"))
                {
                    glfwSetWindowShouldClose(window, GLFW_TRUE);
                }

                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("Model Panel", nullptr, &showModelWindow);
                ImGui::MenuItem("Scene Hierarchy", nullptr, &showSceneHierarchyWindow);
                ImGui::MenuItem("Inspector", nullptr, &showInspectorWindow);
                ImGui::MenuItem("Gizmo", nullptr, &showGizmoWindow);
                ImGui::MenuItem("Editor Visuals", nullptr, &showEditorVisualsWindow);
                ImGui::MenuItem("Stats Window", nullptr, &showStatsWindow);
                ImGui::MenuItem("ImGui Demo", nullptr, &showDemoWindow);

                ImGui::EndMenu();
            }

            ImGui::EndMainMenuBar();
        }

        // --------------------------------------------------------
        // 7-4. Main control panel
        // --------------------------------------------------------

        ImGui::Begin("openxr_motion_lab");

        ImGui::Text("OpenGL + GLFW + GLAD + ImGui + Assimp + ImGuizmo");
        ImGui::Separator();
        ImGui::Text("Editor Camera Controls:");
        ImGui::BulletText("Hold Right Mouse Button to look around");
        ImGui::BulletText("WASD to move");
        ImGui::BulletText("Q / E to move down / up");

        ImGui::Text(
            "Application average %.3f ms/frame (%.1f FPS)",
            1000.0f / io.Framerate,
            io.Framerate
        );

        ImGui::ColorEdit3("Clear Color", clearColor.data());

        if (ImGui::Button("Reset Clear Color"))
        {
            clearColor = {0.10f, 0.10f, 0.12f, 1.00f};
        }

        ImGui::SameLine();

        if (ImGui::Button("Reset Selected Transform"))
        {
            if (ModelInstance* selected = scene.GetSelectedModelInstance())
            {
                selected->position = glm::vec3(0.0f, 0.0f, 0.0f);
                selected->rotation = glm::vec3(0.0f, 0.0f, 0.0f);
                selected->scale = glm::vec3(1.0f, 1.0f, 1.0f);
            }
        }

        ImGui::End();

        // --------------------------------------------------------
        // 7-5. Legacy model and camera panel
        // --------------------------------------------------------

        if (showModelWindow)
        {
            ImGui::Begin("Model", &showModelWindow);

            ImGui::Text("Model path: assets/models/sample.obj");
            ImGui::Text("Loaded: %s", model && model->IsLoaded() ? "true" : "false");

            ImGui::Separator();

            Camera& sceneCamera = scene.GetCamera();

            glm::vec3 cameraPosition = sceneCamera.GetPosition();
            glm::vec3 cameraTarget = sceneCamera.GetTarget();

            if (ImGui::DragFloat3("Camera Position", &cameraPosition.x, 0.05f))
            {
                sceneCamera.SetPosition(cameraPosition);
            }

            if (ImGui::DragFloat3("Camera Target", &cameraTarget.x, 0.05f))
            {
                sceneCamera.SetTarget(cameraTarget);
            }

            ImGui::DragFloat("FOV", &sceneCamera.fovDegrees, 1.0f, 10.0f, 120.0f);

            ImGui::Separator();

            glm::vec3& lightDirection = scene.GetLightDirection();
            ImGui::DragFloat3("Light Direction", &lightDirection.x, 0.01f);

            ImGui::End();
        }

        // --------------------------------------------------------
        // 7-6. Scene editor panels
        // --------------------------------------------------------

        if (showSceneHierarchyWindow)
        {
            DrawSceneHierarchy(scene);
        }

        if (showInspectorWindow)
        {
            DrawInspector(scene);
        }

        if (showGizmoWindow)
        {
            DrawGizmoSettings(currentGizmoOperation, currentGizmoMode);
        }

        // --------------------------------------------------------
        // 7-7. Stats panel
        // --------------------------------------------------------

        if (showStatsWindow)
        {
            ImGui::Begin("Renderer Stats", &showStatsWindow);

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

            ImGui::End();
        }

        if (showDemoWindow)
        {
            ImGui::ShowDemoWindow(&showDemoWindow);
        }

        // --------------------------------------------------------
        // 7-8. Editor visuals panel
        // --------------------------------------------------------

        if (showEditorVisualsWindow)
        {
            ImGui::Begin("Editor Visuals", &showEditorVisualsWindow);

            EditorPrimitiveSettings& editorSettings = renderer.GetEditorPrimitiveSettings();

            ImGui::Checkbox("Show Grid", &editorSettings.showGrid);
            ImGui::Checkbox("Infinite Grid", &editorSettings.infiniteGrid);
            ImGui::DragFloat("Grid Half Size", &editorSettings.gridHalfSize, 1.0f, 1.0f, 500.0f);
            ImGui::DragFloat("Grid Spacing", &editorSettings.gridSpacing, 0.1f, 0.1f, 10.0f);

            ImGui::Separator();

            ImGui::Checkbox("Show Axis", &editorSettings.showAxis);
            ImGui::DragFloat("Axis Length", &editorSettings.axisLength, 0.1f, 0.1f, 100.0f);
            ImGui::DragFloat("Axis Line Width", &editorSettings.axisLineWidth, 0.1f, 1.0f, 10.0f);

            ImGui::End();
        }

        // --------------------------------------------------------
        // 7-9. Render scene
        // --------------------------------------------------------

        int framebufferWidth = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

        renderer.Render(scene, framebufferWidth, framebufferHeight, clearColor);

        // --------------------------------------------------------
        // 7-10. Draw transform gizmo
        // --------------------------------------------------------

        DrawSelectedModelGuizmo(
            scene,
            currentGizmoOperation,
            currentGizmoMode
        );

        // --------------------------------------------------------
        // 7-11. Render ImGui
        // --------------------------------------------------------

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // --------------------------------------------------------
        // 7-12. Present frame
        // --------------------------------------------------------

        glfwSwapBuffers(window);
    }

    // ------------------------------------------------------------
    // 8. Shutdown
    // ------------------------------------------------------------

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}