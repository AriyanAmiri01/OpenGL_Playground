#pragma once
#include "ArHeaders.h"


class ShaderManager {
public:
    ShaderManager() = default;
    ShaderManager(const ShaderManager&) = delete;
    ShaderManager(ShaderManager&&) = delete;
    ~ShaderManager();
    ShaderManager& operator=(const ShaderManager&) = delete;
    ShaderManager& operator=(ShaderManager&&) = delete;
public:
    void UseShader();
    void SetMat4(const std::string& xName, const glm::mat4& xMatrix);
    static std::string loadShaderSource(const std::string& filePath);
    static GLuint compileShader(GLenum type, const std::string& source);
    GLuint createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);
public:
    GLuint shaderProgram = 0;
};