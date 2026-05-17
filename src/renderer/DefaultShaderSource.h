#pragma once

namespace DefaultShaderSource
{
    inline constexpr const char* BasicModelVertex = R"(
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

    inline constexpr const char* BasicModelFragment = R"(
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
}