#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "renderer/Shader.h"

class Camera;

struct EditorPrimitiveSettings
{
    bool showGrid = true;
    bool infiniteGrid = true;
    float gridHalfSize = 50.0f;
    float gridSpacing = 1.0f;

    bool showAxis = true;
    float axisLength = 2.0f;
    float axisLineWidth = 2.0f;
};

class EditorPrimitiveRenderer
{
public:
    EditorPrimitiveRenderer();
    ~EditorPrimitiveRenderer();

    EditorPrimitiveRenderer(const EditorPrimitiveRenderer&) = delete;
    EditorPrimitiveRenderer& operator=(const EditorPrimitiveRenderer&) = delete;

    void Clear();

    void DrawPoint(const glm::vec3& position, const glm::vec4& color, float size = 8.0f);
    void DrawLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color);
    void DrawPlane(const glm::vec3& center, const glm::vec3& normal, float size, const glm::vec4& color);

    void DrawGrid(float halfSize = 10.0f, float spacing = 1.0f);
    void DrawInfiniteGrid(const glm::vec3& cameraPosition, float halfSize = 50.0f, float spacing = 1.0f);
    void DrawAxis(float length = 1.0f, float lineWidth = 2.0f);

    void Render(const Camera& camera, int framebufferWidth, int framebufferHeight);

private:
    struct Vertex
    {
        glm::vec3 position;
        glm::vec4 color;
        float pointSize = 1.0f;
    };

    std::vector<Vertex> pointVertices_;
    std::vector<Vertex> lineVertices_;
    std::vector<Vertex> axisLineVertices_;
    std::vector<Vertex> planeVertices_;

    float axisLineWidth_ = 2.0f;

    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;

    Shader shader_;

    void SetupBuffers();
    void Release();

    void UploadAndDraw(const std::vector<Vertex>& vertices, unsigned int primitiveMode);

    static glm::mat4 BuildViewProjection(const Camera& camera, int framebufferWidth, int framebufferHeight);
};