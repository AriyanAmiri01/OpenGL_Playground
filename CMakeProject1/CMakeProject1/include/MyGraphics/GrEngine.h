#pragma once
#include "ArHeaders.h"
#include "MyGraphics/WindowManager.h"
#include "Mesh.h"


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





    GLuint shaderProgram = 0;

    std::unique_ptr<Mesh> square;
    Transform squareTransform;
    GLint modelLocation = -1;

};

