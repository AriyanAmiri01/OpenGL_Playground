#pragma once
#include "ArHeaders.h"
#include "MyGraphics/WindowManager.h"


class grEngine {
public:
    grEngine();
    ~grEngine();
public:
    void Run();
    void HandleEvents();
    void Render();
private:
    WindowManager windowManager;

    std::array<float, 9> vertices = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    GLuint VBO = 0;
    GLuint VAO = 0;
    GLuint shaderProgram = 0;

};

