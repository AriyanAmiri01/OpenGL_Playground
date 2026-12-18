#include "MyGraphics/ShaderManager.h"




void ShaderManager::UseShader()
{
    glUseProgram(shaderProgram);
}

ShaderManager::~ShaderManager()
{
    if (shaderProgram != 0)
        glDeleteProgram(shaderProgram);
}

void ShaderManager::SetMat4(const std::string& xName, const glm::mat4& xMatrix)
{
    GLint location = glGetUniformLocation(
        shaderProgram,
        xName.c_str()
    );

    if (location == -1)
    {
        std::cerr << "Uniform not found: " << xName << '\n';
        return;
    }

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, xName.c_str()),
        1,
        GL_FALSE,
        glm::value_ptr(xMatrix)
    );
}

std::string ShaderManager::loadShaderSource(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cerr << "Failed to open shader: " << filePath << '\n';
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

GLuint ShaderManager::compileShader(GLenum type, const std::string& source)
{
    // Create a shader object
    GLuint shader = glCreateShader(type);

    // Provide the shader source code
    const char* sourceCode = source.c_str();
    glShaderSource(shader, 1, &sourceCode, nullptr);

    // Compile the shader
    glCompileShader(shader);

    // Check compilation status
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetShaderInfoLog(shader, 512, nullptr, infoLog);

        std::cerr << "Shader compilation failed:\n"
            << infoLog << '\n';

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint ShaderManager::createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath)
{
  // Load shader source code
    std::string vertexSource = loadShaderSource(vertexPath);
    std::string fragmentSource = loadShaderSource(fragmentPath);

    if (vertexSource.empty() || fragmentSource.empty())
        return 0;

    // Compile shaders
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0)
            glDeleteShader(vertexShader);

        if (fragmentShader != 0)
            glDeleteShader(fragmentShader);

        return 0;
    }

    // Create the shader program
    GLuint program = glCreateProgram();

    // Attach shaders to the program
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    // Link the program
    glLinkProgram(program);

    // Check linking status
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(program, 512, nullptr, infoLog);

        std::cerr << "Shader linking failed:\n"
            << infoLog << '\n';

        glDeleteProgram(program);
        program = 0;
    }

    // Shaders are no longer needed after linking
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (program == 0)
    {
        EXCEPT_FREE("Failed to create shader program");
    }
    shaderProgram = program;
    return program;
}