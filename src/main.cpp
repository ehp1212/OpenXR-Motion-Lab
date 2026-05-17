#include <iostream>
#include <memory>
#include <array>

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
#include "scene/CameraController.h"

#include "renderer/Renderer.h"
#include "renderer/Model.h"
#include "renderer/Camera.h"

#include "editor/EditorUI.h"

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

static void DrawSelectedModelGuizmo(
    Scene& scene,
    const EditorViewport& viewport,
    ImGuizmo::OPERATION currentOperation,
    ImGuizmo::MODE currentMode
)
{
    ModelInstance* selectedInstance = scene.GetSelectedModelInstance();

    if (!selectedInstance)
    {
        return;
    }

    if (viewport.imguiWidth <= 0.0f || viewport.imguiHeight <= 0.0f)
    {
        return;
    }

    Camera& camera = scene.GetCamera();

    const float aspectRatio = viewport.imguiWidth / viewport.imguiHeight;

    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = camera.GetProjectionMatrix(aspectRatio);
    glm::mat4 modelMatrix = BuildTransformMatrix(*selectedInstance);

    ImGuizmo::SetOrthographic(false);
    ImGuizmo::SetDrawlist(ImGui::GetForegroundDrawList());

    ImGuizmo::SetRect(
        viewport.imguiX,
        viewport.imguiY,
        viewport.imguiWidth,
        viewport.imguiHeight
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
    // 4. Create core systems and scene
    // ------------------------------------------------------------

    Renderer renderer{};
    Scene scene{};
    CameraController cameraController{};
    EditorUI editorUI{};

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
    // 6. Runtime state
    // ------------------------------------------------------------

    bool showDemoWindow = false;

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
        // 7-3. Draw editor UI
        // ------------------------------------------------------------

        EditorViewport editorViewport = editorUI.Draw(
            window,
            scene,
            renderer,
            model,
            clearColor,
            currentGizmoOperation,
            currentGizmoMode,
            showDemoWindow
        );

        // --------------------------------------------------------
        // 7-4. Render scene into the left viewport
        // ------------------------------------------------------------

        renderer.Render(
            scene,
            editorViewport.framebufferX,
            editorViewport.framebufferY,
            editorViewport.framebufferWidth,
            editorViewport.framebufferHeight,
            clearColor
        );

        // --------------------------------------------------------
        // 7-5. Draw transform gizmo over the scene viewport
        // ------------------------------------------------------------

        DrawSelectedModelGuizmo(
            scene,
            editorViewport,
            currentGizmoOperation,
            currentGizmoMode
        );

        // --------------------------------------------------------
        // 7-6. Render ImGui
        // ------------------------------------------------------------

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // --------------------------------------------------------
        // 7-7. Present frame
        // ------------------------------------------------------------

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