#include <iostream>

// GLAD는 OpenGL 함수 로더입니다.
// 반드시 GLFW보다 먼저 include하는 것이 안전합니다.
#include <glad/glad.h>

// GLFW는 window 생성, OpenGL context 생성, 입력/이벤트 처리를 담당합니다.
#include <GLFW/glfw3.h>

// Dear ImGui core
#include "imgui.h"

// ImGui backend: GLFW 입력 처리 + OpenGL3 렌더링
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


static void GlfwErrorCallback(int error, const char* description)
{
    std::cerr << "[GLFW] Error " << error << ": " << description << std::endl;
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

    // OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // ------------------------------------------------------------
    // 2. Window + OpenGL Context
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

    // Set OpenGL context to this window
    glfwMakeContextCurrent(window);

    // VSync on (1 - monitor refresh rate / 0 - unlimited)
    glfwSwapInterval(1);

    // ------------------------------------------------------------
    // 3. Initialize GLAD
    // ------------------------------------------------------------

    // Set OpenGL function address to this context, should be called after glfwMakeContextCurrent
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
    // 4. Initialize ImGui
    // ------------------------------------------------------------

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    // Keyboard navigation
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Basic style
    ImGui::StyleColorsDark();

    // OpenGL 3.3 Core Profile - GLSL version string.
    const char* glslVersion = "#version 330";

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glslVersion);

    // ------------------------------------------------------------
    // 5. Rendering state variables
    // ------------------------------------------------------------

    bool showDemoWindow = true;
    bool showStatsWindow = true;

    float clearColor[4] = {
        0.10f,
        0.10f,
        0.12f,
        1.00f
    };

    // ------------------------------------------------------------
    // 6. Main Loop
    // ------------------------------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        // OS Event.
        glfwPollEvents();

        // --------------------------------------------------------
        // 6-1. ImGui new frame
        // --------------------------------------------------------

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --------------------------------------------------------
        // 6-2. ImGui UI
        // --------------------------------------------------------

        /* Toolbar */
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("Open")) {}
                if (ImGui::MenuItem("Save")) {}
                if (ImGui::MenuItem("Exit")) {}

                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("Show Stats", nullptr, &showStatsWindow);
                ImGui::MenuItem("Show Demo", nullptr, &showDemoWindow);

                ImGui::EndMenu();
            }

            ImGui::EndMainMenuBar();
        }

        ImGui::Begin("openxr_motion_lab");

        ImGui::Text("OpenGL + GLFW + GLAD + ImGui");
        ImGui::Separator();

        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0f / io.Framerate,
                    io.Framerate);

        ImGui::ColorEdit3("Clear Color", clearColor);

        ImGui::Checkbox("Show ImGui Demo Window", &showDemoWindow);
        ImGui::Checkbox("Show Stats Window", &showStatsWindow);

        if (ImGui::Button("Reset Clear Color"))
        {
            clearColor[0] = 0.10f;
            clearColor[1] = 0.10f;
            clearColor[2] = 0.12f;
            clearColor[3] = 1.00f;
        }

        ImGui::End();

        if (showDemoWindow)
        {
            ImGui::ShowDemoWindow(&showDemoWindow);
        }

        if (showStatsWindow)
        {
            ImGui::Begin("Renderer Stats");
            ImGui::Text("This panel will later show:");
            ImGui::BulletText("Draw calls");
            ImGui::BulletText("Frame time");
            ImGui::BulletText("OpenXR headset pose");
            ImGui::BulletText("IK solver debug values");
            ImGui::BulletText("Skeleton bone count");
            ImGui::End();
        }

        // --------------------------------------------------------
        // 6-3. OpenGL Rendering
        // --------------------------------------------------------

        int framebufferWidth = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

        // Set viewport
        glViewport(0, 0, framebufferWidth, framebufferHeight);

        // Background
        glClearColor(
            clearColor[0],
            clearColor[1],
            clearColor[2],
            clearColor[3]
        );

        // Clear color buffer
        // Should clear depth if used later
        glClear(GL_COLOR_BUFFER_BIT);

        // --------------------------------------------------------
        // 6-4. ImGui Rendering
        // --------------------------------------------------------

        ImGui::Render();

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // --------------------------------------------------------
        // 6-5. 화면에 표시
        // --------------------------------------------------------

        // Swap back buffer and front buffer
        // This display the result
        glfwSwapBuffers(window);
    }

    // ------------------------------------------------------------
    // 7. Clear
    // ------------------------------------------------------------

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}