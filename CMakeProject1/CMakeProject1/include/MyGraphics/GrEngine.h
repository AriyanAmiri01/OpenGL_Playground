#pragma once
#include "ArHeaders.h"
#include "MyGraphics/WindowManager.h"
#include "Mesh.h"
#include "MyGeoFactory/GeoFactory.h"
#include "ShaderManager.h"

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
    ShaderManager shaderManager;
    GLuint shaderProgram = 0;
private:
    std::unique_ptr<Mesh> testMesh;
    Transform transform1;
    GLint modelLocation = -1;   // [TODO] : We probably don't need it
};