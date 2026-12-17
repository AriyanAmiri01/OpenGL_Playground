#pragma once
#include "ArHeaders.h"


class ShaderManager {
public:
    ShaderManager() = default;
    ShaderManager(const ShaderManager&) = delete;
    ShaderManager(ShaderManager&&) = delete;
    ShaderManager& operator=(const ShaderManager&) = delete;
    ShaderManager& operator=(ShaderManager&&) = delete;
public:
    static std::string loadShaderSource(const std::string& filePath);
    static GLuint compileShader(GLenum type, const std::string& source);
    static GLuint createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);
};