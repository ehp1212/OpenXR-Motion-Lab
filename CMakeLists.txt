cmake_minimum_required(VERSION 3.20)

project(openxr_motion_lab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/glfw)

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
)

target_include_directories(openxr_motion_lab
        PRIVATE
        external/glad/include
        external/glfw/include
        external/imgui
        external/imgui/backends
)

target_link_libraries(openxr_motion_lab
        PRIVATE
        glfw
)

if (WIN32)
    target_link_libraries(openxr_motion_lab
            PRIVATE
            opengl32
    )
elseif (UNIX)
    find_package(OpenGL REQUIRED)

    target_link_libraries(openxr_motion_lab
            PRIVATE
            OpenGL::GL
    )
endif()