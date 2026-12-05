#include "core/Shader.h"
#include "core/Paths.h"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <sstream>

static std::string readTextFile(const std::string& relativePath)
{
    std::ifstream file(projectPath(relativePath));
    if (!file)
    {
        std::cerr << "Missing shader file: " << relativePath << "\n";
        return "";
    }
    std::stringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

static unsigned int compileStage(GLenum stage, const std::string& source, const std::string& path)
{
    unsigned int stageId = glCreateShader(stage);
    const char* sourceText = source.c_str();
    glShaderSource(stageId, 1, &sourceText, nullptr);
    glCompileShader(stageId);

    int compiled = 0;
    glGetShaderiv(stageId, GL_COMPILE_STATUS, &compiled);
    if (!compiled)
    {
        char log[1024];
        glGetShaderInfoLog(stageId, sizeof(log), nullptr, log);
        std::cerr << "Shader compile error in " << path << ":\n" << log << "\n";
        glDeleteShader(stageId);
        return 0;
    }
    return stageId;
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::string vertexSource = readTextFile(vertexPath);
    std::string fragmentSource = readTextFile(fragmentPath);
    if (vertexSource.empty() || fragmentSource.empty())
        return;

    unsigned int vertexStage = compileStage(GL_VERTEX_SHADER, vertexSource, vertexPath);
    unsigned int fragmentStage = compileStage(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath);
    if (vertexStage == 0 || fragmentStage == 0)
    {
        glDeleteShader(vertexStage);
        glDeleteShader(fragmentStage);
        return;
    }

    programId = glCreateProgram();
    glAttachShader(programId, vertexStage);
    glAttachShader(programId, fragmentStage);
    glLinkProgram(programId);
    glDeleteShader(vertexStage);
    glDeleteShader(fragmentStage);

    int linked = 0;
    glGetProgramiv(programId, GL_LINK_STATUS, &linked);
    if (!linked)
    {
        char log[1024];
        glGetProgramInfoLog(programId, sizeof(log), nullptr, log);
        std::cerr << "Shader link error (" << vertexPath << " + " << fragmentPath << "):\n" << log << "\n";
        glDeleteProgram(programId);
        programId = 0;
    }
}

Shader::~Shader()
{
    glDeleteProgram(programId);
}

void Shader::use() const
{
    glUseProgram(programId);
}

int Shader::location(const std::string& name) const
{
    return glGetUniformLocation(programId, name.c_str());
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(location(name), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(location(name), value);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    glUniform3fv(location(name), 1, glm::value_ptr(value));
}

void Shader::setVec4(const std::string& name, const glm::vec4& value) const
{
    glUniform4fv(location(name), 1, glm::value_ptr(value));
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const
{
    glUniformMatrix4fv(location(name), 1, GL_FALSE, glm::value_ptr(value));
}
