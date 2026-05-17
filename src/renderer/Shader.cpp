#include "renderer/Shader.h"

#include <iostream>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader()
    : Shader(DefaultShaderSource::BasicModelVertex, DefaultShaderSource::BasicModelFragment)
{
}

Shader::Shader(const char* vertexSource, const char* fragmentSource)
{
    unsigned int vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    programId_ = glCreateProgram();
    glAttachShader(programId_, vertexShader);
    glAttachShader(programId_, fragmentShader);
    glLinkProgram(programId_);

    CheckCompileError(programId_, "PROGRAM");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader()
{
    if (programId_ != 0)
    {
        glDeleteProgram(programId_);
    }
}

void Shader::Use() const
{
    glUseProgram(programId_);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& value) const
{
    glUniformMatrix4fv(
        glGetUniformLocation(programId_, name.c_str()),
        1,
        GL_FALSE,
        glm::value_ptr(value)
    );
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const
{
    glUniform3fv(
        glGetUniformLocation(programId_, name.c_str()),
        1,
        glm::value_ptr(value)
    );
}

void Shader::SetFloat(const std::string& name, float value) const
{
    glUniform1f(
        glGetUniformLocation(programId_, name.c_str()),
        value
    );
}

unsigned int Shader::CompileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    CheckCompileError(shader, type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");

    return shader;
}

void Shader::CheckCompileError(unsigned int shader, const std::string& type)
{
    int success = 0;
    char infoLog[1024];

    if (type != "PROGRAM")
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "Shader compile error [" << type << "]:\n"
                      << infoLog << std::endl;
        }
    }
    else
    {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);

        if (!success)
        {
            glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "Shader link error [" << type << "]:\n"
                      << infoLog << std::endl;
        }
    }
}