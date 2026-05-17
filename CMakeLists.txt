cmake_minimum_required(VERSION 3.20)

project(openxr_motion_lab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/glfw)

find_package(OpenGL REQUIRED)
find_package(assimp REQUIRED)

add_executable(openxr_motion_lab
        src/main.cpp
        external/glad/src/glad.c

        external/imgui/imgui.cpp
        external/imgui/imgui_demo.cpp
        external/imgui/imgui_draw.cpp
        external/imgui/imgui_tables.cpp
        external/imgui/imgui_widgets.cpp

        external/imgui/backends/imgui_impl_glfw.cpp
        external/imgui/backends/imgui_impl_opengl3.cpp

        external/ImGuizmo/ImGuizmo.cpp

        src/renderer/Shader.cpp
        src/renderer/Shader.h
        src/renderer/Mesh.cpp
        src/renderer/Mesh.h
        src/renderer/Model.cpp
        src/renderer/Model.h
        src/renderer/Camera.cpp
        src/renderer/Camera.h
        src/renderer/DefaultShaderSource.h
        src/renderer/Renderer.cpp
        src/renderer/Renderer.h

        src/scene/Scene.cpp
        src/scene/Scene.h
        src/scene/ModelInstance.h
        src/scene/CameraController.cpp

        src/editor/EditorPrimitiveRenderer.cpp
        src/editor/EditorPrimitiveRenderer.h
        src/editor/EditorUI.cpp
        src/editor/EditorUI.h
)

target_include_directories(openxr_motion_lab
        PRIVATE
        src
        external/glad/include
        external/glfw/include
        external/imgui
        external/imgui/backends
        external/ImGuizmo
)

target_link_libraries(openxr_motion_lab
        PRIVATE
        glfw
        OpenGL::GL
        assimp::assimp
)

if (WIN32)
    target_link_libraries(openxr_motion_lab
            PRIVATE
            opengl32
    )
elseif (UNIX)
    target_link_libraries(openxr_motion_lab
            PRIVATE
            OpenGL::GL
    )
endif()