#pragma once

#include <string>
#include <glm/glm.hpp>
#include "renderer/DefaultShaderSource.h"

class Shader
{
public:
    Shader();
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void Use() const;

    void SetMat4(const std::string& name, const glm::mat4& value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetFloat(const std::string& name, float value) const;

private:
    unsigned int programId_ = 0;

    static unsigned int CompileShader(unsigned int type, const char* source);
    static void CheckCompileError(unsigned int shader, const std::string& type);
};