#pragma once
#include "ArHeaders.h"
#include "MyGraphics/WindowManager.h"
#include "Mesh.h"
#include "MyGeoFactory/GeoFactory.h"
#include "ShaderManager.h"
#include "Camera.h"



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
    Camera camera;
private:
    std::unique_ptr<Mesh> testMesh;
    Transform transform1;
    GLint modelLocation = -1;
    ProjectionMatrix projectionMatrix;
};