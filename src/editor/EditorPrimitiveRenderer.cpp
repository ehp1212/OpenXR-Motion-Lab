#include "editor/EditorPrimitiveRenderer.h"

#include <cmath>

#include <glad/glad.h>

#include <glm/gtc/matrix_transform.hpp>

#include "renderer/Camera.h"

namespace
{
    constexpr const char* EditorPrimitiveVertexShader = R"(
#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor;
layout (location = 2) in float aPointSize;

uniform mat4 uViewProjection;

out vec4 vColor;

void main()
{
    vColor = aColor;
    gl_Position = uViewProjection * vec4(aPosition, 1.0);
    gl_PointSize = aPointSize;
}
)";

    constexpr const char* EditorPrimitiveFragmentShader = R"(
#version 330 core

in vec4 vColor;

out vec4 FragColor;

void main()
{
    FragColor = vColor;
}
)";
}

EditorPrimitiveRenderer::EditorPrimitiveRenderer()
    : shader_(EditorPrimitiveVertexShader, EditorPrimitiveFragmentShader)
{
    SetupBuffers();
}

EditorPrimitiveRenderer::~EditorPrimitiveRenderer()
{
    Release();
}

void EditorPrimitiveRenderer::Clear()
{
    pointVertices_.clear();
    lineVertices_.clear();
    axisLineVertices_.clear();
    planeVertices_.clear();
}

void EditorPrimitiveRenderer::DrawPoint(
    const glm::vec3& position,
    const glm::vec4& color,
    float size
)
{
    pointVertices_.push_back(Vertex{
        position,
        color,
        size
    });
}

void EditorPrimitiveRenderer::DrawLine(
    const glm::vec3& start,
    const glm::vec3& end,
    const glm::vec4& color
)
{
    lineVertices_.push_back(Vertex{
        start,
        color,
        1.0f
    });

    lineVertices_.push_back(Vertex{
        end,
        color,
        1.0f
    });
}

void EditorPrimitiveRenderer::DrawPlane(
    const glm::vec3& center,
    const glm::vec3& normal,
    float size,
    const glm::vec4& color
)
{
    glm::vec3 n = glm::normalize(normal);

    glm::vec3 referenceUp = std::abs(n.y) < 0.99f
        ? glm::vec3(0.0f, 1.0f, 0.0f)
        : glm::vec3(1.0f, 0.0f, 0.0f);

    glm::vec3 tangent = glm::normalize(glm::cross(referenceUp, n));
    glm::vec3 bitangent = glm::normalize(glm::cross(n, tangent));

    const float halfSize = size * 0.5f;

    glm::vec3 p0 = center + (-tangent - bitangent) * halfSize;
    glm::vec3 p1 = center + ( tangent - bitangent) * halfSize;
    glm::vec3 p2 = center + ( tangent + bitangent) * halfSize;
    glm::vec3 p3 = center + (-tangent + bitangent) * halfSize;

    // First triangle
    planeVertices_.push_back(Vertex{p0, color, 1.0f});
    planeVertices_.push_back(Vertex{p1, color, 1.0f});
    planeVertices_.push_back(Vertex{p2, color, 1.0f});

    // Second triangle
    planeVertices_.push_back(Vertex{p2, color, 1.0f});
    planeVertices_.push_back(Vertex{p3, color, 1.0f});
    planeVertices_.push_back(Vertex{p0, color, 1.0f});
}

void EditorPrimitiveRenderer::DrawAxis(float length, float lineWidth)
{
    axisLineWidth_ = lineWidth;

    axisLineVertices_.push_back(Vertex{
        glm::vec3(0.0f),
        glm::vec4(1.0f, 0.1f, 0.1f, 1.0f),
        1.0f
    });

    axisLineVertices_.push_back(Vertex{
        glm::vec3(length, 0.0f, 0.0f),
        glm::vec4(1.0f, 0.1f, 0.1f, 1.0f),
        1.0f
    });

    axisLineVertices_.push_back(Vertex{
        glm::vec3(0.0f),
        glm::vec4(0.1f, 1.0f, 0.1f, 1.0f),
        1.0f
    });

    axisLineVertices_.push_back(Vertex{
        glm::vec3(0.0f, length, 0.0f),
        glm::vec4(0.1f, 1.0f, 0.1f, 1.0f),
        1.0f
    });

    axisLineVertices_.push_back(Vertex{
        glm::vec3(0.0f),
        glm::vec4(0.1f, 0.3f, 1.0f, 1.0f),
        1.0f
    });

    axisLineVertices_.push_back(Vertex{
        glm::vec3(0.0f, 0.0f, length),
        glm::vec4(0.1f, 0.3f, 1.0f, 1.0f),
        1.0f
    });
}
void EditorPrimitiveRenderer::DrawInfiniteGrid(
    const glm::vec3& cameraPosition,
    float halfSize,
    float spacing
)
{
    if (spacing <= 0.0f)
    {
        return;
    }

    const glm::vec4 gridColor(0.35f, 0.35f, 0.35f, 0.35f);
    const glm::vec4 majorColor(0.55f, 0.55f, 0.55f, 0.55f);
    const glm::vec4 xAxisColor(0.85f, 0.15f, 0.15f, 0.9f);
    const glm::vec4 zAxisColor(0.15f, 0.35f, 0.85f, 0.9f);

    const float centerX = std::floor(cameraPosition.x / spacing) * spacing;
    const float centerZ = std::floor(cameraPosition.z / spacing) * spacing;

    const int lineCount = static_cast<int>(halfSize / spacing);

    for (int i = -lineCount; i <= lineCount; ++i)
    {
        const float x = centerX + static_cast<float>(i) * spacing;
        const float z = centerZ + static_cast<float>(i) * spacing;

        glm::vec4 xLineColor = gridColor;
        glm::vec4 zLineColor = gridColor;

        if (static_cast<int>(std::round(x / spacing)) % 10 == 0)
        {
            xLineColor = majorColor;
        }

        if (static_cast<int>(std::round(z / spacing)) % 10 == 0)
        {
            zLineColor = majorColor;
        }

        if (std::abs(x) < 0.0001f)
        {
            xLineColor = zAxisColor;
        }

        if (std::abs(z) < 0.0001f)
        {
            zLineColor = xAxisColor;
        }

        DrawLine(
            glm::vec3(x, 0.0f, centerZ - halfSize),
            glm::vec3(x, 0.0f, centerZ + halfSize),
            xLineColor
        );

        DrawLine(
            glm::vec3(centerX - halfSize, 0.0f, z),
            glm::vec3(centerX + halfSize, 0.0f, z),
            zLineColor
        );
    }
}

void EditorPrimitiveRenderer::DrawGrid(float halfSize, float spacing)
{
    const glm::vec4 gridColor(0.35f, 0.35f, 0.35f, 0.45f);
    const glm::vec4 centerColor(0.65f, 0.65f, 0.65f, 0.8f);

    const int lineCount = static_cast<int>(halfSize / spacing);

    for (int i = -lineCount; i <= lineCount; ++i)
    {
        const float p = static_cast<float>(i) * spacing;

        const glm::vec4 color = i == 0 ? centerColor : gridColor;

        DrawLine(
            glm::vec3(-halfSize, 0.0f, p),
            glm::vec3( halfSize, 0.0f, p),
            color
        );

        DrawLine(
            glm::vec3(p, 0.0f, -halfSize),
            glm::vec3(p, 0.0f,  halfSize),
            color
        );
    }
}

void EditorPrimitiveRenderer::Render(
    const Camera& camera,
    int framebufferWidth,
    int framebufferHeight
)
{
    if (framebufferWidth <= 0 || framebufferHeight <= 0)
    {
        return;
    }

    const glm::mat4 viewProjection =
        BuildViewProjection(camera, framebufferWidth, framebufferHeight);

    shader_.Use();
    shader_.SetMat4("uViewProjection", viewProjection);

    glBindVertexArray(vao_);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Draw transparent planes first.
    if (!planeVertices_.empty())
    {
        UploadAndDraw(planeVertices_, GL_TRIANGLES);
    }

    glLineWidth(1.0f);

    if (!lineVertices_.empty())
    {
        UploadAndDraw(lineVertices_, GL_LINES);
    }

    glLineWidth(axisLineWidth_);

    if (!axisLineVertices_.empty())
    {
        UploadAndDraw(axisLineVertices_, GL_LINES);
    }

    glLineWidth(1.0f);

    glEnable(GL_PROGRAM_POINT_SIZE);

    if (!pointVertices_.empty())
    {
        UploadAndDraw(pointVertices_, GL_POINTS);
    }

    glDisable(GL_PROGRAM_POINT_SIZE);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
}

void EditorPrimitiveRenderer::SetupBuffers()
{
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);

    glBufferData(
        GL_ARRAY_BUFFER,
        0,
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, position))
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        4,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, color))
    );

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        1,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, pointSize))
    );

    glBindVertexArray(0);
}

void EditorPrimitiveRenderer::Release()
{
    if (vbo_ != 0)
    {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }

    if (vao_ != 0)
    {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
}

void EditorPrimitiveRenderer::UploadAndDraw(
    const std::vector<Vertex>& vertices,
    unsigned int primitiveMode
)
{
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);

    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    glDrawArrays(
        primitiveMode,
        0,
        static_cast<GLsizei>(vertices.size())
    );
}

glm::mat4 EditorPrimitiveRenderer::BuildViewProjection(
    const Camera& camera,
    int framebufferWidth,
    int framebufferHeight
)
{
    const float aspectRatio =
        static_cast<float>(framebufferWidth) /
        static_cast<float>(framebufferHeight);

    return camera.GetProjectionMatrix(aspectRatio) * camera.GetViewMatrix();
}