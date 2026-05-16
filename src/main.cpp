#include <iostream>
#include <memory>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "renderer/Shader.h"
#include "renderer/Model.h"
#include "renderer/Camera.h"

static void GlfwErrorCallback(int error, const char* description)
{
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main()
{
    // ------------------------------------------------------------
    // 1. GLFW 초기화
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
    // 2. Window + OpenGL Context 생성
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
    // 3. GLAD 초기화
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

    // 3D 렌더링용 depth test
    glEnable(GL_DEPTH_TEST);

    // ------------------------------------------------------------
    // 4. Shader / Camera / Model 준비
    // ------------------------------------------------------------

    const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec3 vWorldPosition;

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    vWorldPosition = worldPosition.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;

    gl_Position = uProjection * uView * worldPosition;
}
)";

    const char* fragmentShaderSource = R"(
#version 330 core

in vec3 vNormal;
in vec3 vWorldPosition;

out vec4 FragColor;

uniform vec3 uLightDirection;
uniform vec3 uBaseColor;

void main()
{
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(-uLightDirection);

    float diffuse = max(dot(normal, lightDir), 0.15);
    vec3 color = uBaseColor * diffuse;

    FragColor = vec4(color, 1.0);
}
)";

    Shader modelShader(vertexShaderSource, fragmentShaderSource);
    Camera camera;

    std::unique_ptr<Model> model = std::make_unique<Model>("assets/models/sample.obj");

    glm::vec3 modelPosition(0.0f, 0.0f, 0.0f);
    glm::vec3 modelScale(1.0f, 1.0f, 1.0f);
    glm::vec3 baseColor(0.8f, 0.75f, 0.65f);

    // ------------------------------------------------------------
    // 5. ImGui 초기화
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
    // 6. UI / 렌더링 상태 변수
    // ------------------------------------------------------------

    bool showDemoWindow = false;
    bool showStatsWindow = true;
    bool showModelWindow = true;

    float clearColor[4] = {
        0.10f,
        0.10f,
        0.12f,
        1.00f
    };

    // ------------------------------------------------------------
    // 7. Main Loop
    // ------------------------------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        // --------------------------------------------------------
        // 7-1. 이벤트 처리
        // --------------------------------------------------------

        glfwPollEvents();

        // --------------------------------------------------------
        // 7-2. ImGui 새 프레임 시작
        // --------------------------------------------------------

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --------------------------------------------------------
        // 7-3. Main Menu Bar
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
                ImGui::MenuItem("Stats Window", nullptr, &showStatsWindow);
                ImGui::MenuItem("ImGui Demo", nullptr, &showDemoWindow);

                ImGui::EndMenu();
            }

            ImGui::EndMainMenuBar();
        }

        // --------------------------------------------------------
        // 7-4. Toolbar / Main Panel
        // --------------------------------------------------------

        ImGui::Begin("openxr_motion_lab");

        ImGui::Text("OpenGL + GLFW + GLAD + ImGui + Assimp");
        ImGui::Separator();

        ImGui::Text(
            "Application average %.3f ms/frame (%.1f FPS)",
            1000.0f / io.Framerate,
            io.Framerate
        );

        ImGui::ColorEdit3("Clear Color", clearColor);

        if (ImGui::Button("Reset Clear Color"))
        {
            clearColor[0] = 0.10f;
            clearColor[1] = 0.10f;
            clearColor[2] = 0.12f;
            clearColor[3] = 1.00f;
        }

        ImGui::SameLine();

        if (ImGui::Button("Reset Model Transform"))
        {
            modelPosition = glm::vec3(0.0f, 0.0f, 0.0f);
            modelScale = glm::vec3(1.0f, 1.0f, 1.0f);
        }

        ImGui::End();

        // --------------------------------------------------------
        // 7-5. Model Panel
        // --------------------------------------------------------

        if (showModelWindow)
        {
            ImGui::Begin("Model", &showModelWindow);

            ImGui::Text("Model path: assets/models/sample.obj");
            ImGui::Text("Loaded: %s", model && model->IsLoaded() ? "true" : "false");

            ImGui::Separator();

            ImGui::DragFloat3("Model Position", &modelPosition.x, 0.01f);
            ImGui::DragFloat3("Model Scale", &modelScale.x, 0.01f, 0.01f, 10.0f);
            ImGui::ColorEdit3("Base Color", &baseColor.x);

            ImGui::Separator();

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

            ImGui::End();
        }

        // --------------------------------------------------------
        // 7-6. Stats Panel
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
        // 7-7. OpenGL 렌더링 준비
        // --------------------------------------------------------

        int framebufferWidth = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

        glViewport(0, 0, framebufferWidth, framebufferHeight);

        glClearColor(
            clearColor[0],
            clearColor[1],
            clearColor[2],
            clearColor[3]
        );

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // --------------------------------------------------------
        // 7-8. 3D Model 렌더링
        // --------------------------------------------------------

        float aspectRatio = 1.0f;

        if (framebufferHeight > 0)
        {
            aspectRatio =
                static_cast<float>(framebufferWidth) /
                static_cast<float>(framebufferHeight);
        }

        glm::mat4 modelMatrix(1.0f);
        modelMatrix = glm::translate(modelMatrix, modelPosition);
        modelMatrix = glm::scale(modelMatrix, modelScale);

        modelShader.Use();
        modelShader.SetMat4("uModel", modelMatrix);
        modelShader.SetMat4("uView", camera.GetViewMatrix());
        modelShader.SetMat4("uProjection", camera.GetProjectionMatrix(aspectRatio));
        modelShader.SetVec3("uLightDirection", glm::vec3(-0.4f, -1.0f, -0.3f));
        modelShader.SetVec3("uBaseColor", baseColor);

        if (model && model->IsLoaded())
        {
            model->Draw(modelShader);
        }

        // --------------------------------------------------------
        // 7-9. ImGui 렌더링
        // --------------------------------------------------------

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // --------------------------------------------------------
        // 7-10. Buffer Swap
        // --------------------------------------------------------

        glfwSwapBuffers(window);
    }

    // ------------------------------------------------------------
    // 8. 종료 처리
    // ------------------------------------------------------------

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}