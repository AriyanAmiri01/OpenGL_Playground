
#pragma once

#include "ArHeaders.h"

class Camera
{
private:

public:
    Camera();
    void CameraInspector();

public: 
    // Projection management
    void UpdateProjection();
    const glm::mat4& GetProjectionMatrix() const;


public:
    // Camera controll
    void Rotate(float deltaYaw, float deltaPitch);
    void Zoom(float deltaDistance);
    void SetTarget(const glm::vec3& newTarget);
    const glm::mat4& GetViewMatrix() const;


private:
    // Camera systems
    ProjectionMatrix projectionMatrix;

    // Projection settings
    OrbitalCamera orbitalCamera;
};
