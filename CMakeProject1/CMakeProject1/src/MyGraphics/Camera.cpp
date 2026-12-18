#include "MyGraphics/Camera.h"




Camera::Camera()
{
    orbitalCamera.Update();
    UpdateProjection();
}

void Camera::CameraInspector()
{
    ImGui::Begin("Camera Inspector");

    // Projection settings
    if (ImGui::CollapsingHeader("Projection"))
    {
        bool projectionChanged = false;

        projectionChanged |= ImGui::DragFloat(
            "FOV", &projectionMatrix.fov,
            0.1f, 10.0f, 120.0f
        );

        projectionChanged |= ImGui::DragFloat(
            "Aspect Ratio", &projectionMatrix.aspectRatio,
            0.01f, 0.1f, 5.0f
        );

        projectionChanged |= ImGui::DragFloat(
            "Near Plane", &projectionMatrix.nearPlane,
            0.01f, 0.01f, 10.0f
        );

        projectionChanged |= ImGui::DragFloat(
            "Far Plane", &projectionMatrix.farPlane,
            1.0f, 10.0f, 1000.0f
        );

        if (projectionChanged)
            UpdateProjection();
    }


    // Orbit settings
    if (ImGui::CollapsingHeader("Orbit"))
    {
        bool orbitChanged = false;

        orbitChanged |= ImGui::DragFloat3(
            "Target", &orbitalCamera.target.x, 0.05f
        );

        orbitChanged |= ImGui::DragFloat(
            "Yaw", &orbitalCamera.yaw, 0.5f
        );

        orbitChanged |= ImGui::DragFloat(
            "Pitch", &orbitalCamera.pitch, 0.5f,
            OrbitalCamera::MIN_PITCH,
            OrbitalCamera::MAX_PITCH
        );

        if (orbitChanged)
            orbitalCamera.Update();
    }


    // Zoom settings
    if (ImGui::CollapsingHeader("Zoom"))
    {
        bool zoomChanged = false;

        zoomChanged |= ImGui::DragFloat(
            "Distance", &orbitalCamera.distance, 0.05f,
            orbitalCamera.minDistance,
            orbitalCamera.maxDistance
        );

        zoomChanged |= ImGui::DragFloat(
            "Minimum Distance", &orbitalCamera.minDistance,
            0.05f, 0.01f,
            orbitalCamera.maxDistance - 0.01f
        );

        zoomChanged |= ImGui::DragFloat(
            "Maximum Distance", &orbitalCamera.maxDistance,
            0.1f,
            orbitalCamera.minDistance + 0.01f,
            500.0f
        );

        if (zoomChanged)
        {
            orbitalCamera.distance = glm::clamp(
                orbitalCamera.distance,
                orbitalCamera.minDistance,
                orbitalCamera.maxDistance
            );

            orbitalCamera.Update();
        }
    }

    ImGui::End();
}


void Camera::UpdateProjection()
{
    projectionMatrix.projection = glm::perspective(
        glm::radians(projectionMatrix.fov),
        projectionMatrix.aspectRatio,
        projectionMatrix.nearPlane,
        projectionMatrix.farPlane
    );
}
const glm::mat4& Camera::GetProjectionMatrix() const
{
    return projectionMatrix.projection;
}



void Camera::Rotate(float deltaYaw, float deltaPitch)
{
    orbitalCamera.Rotate(deltaYaw, deltaPitch);
}
void Camera::Zoom(float deltaDistance)
{
    orbitalCamera.Zoom(deltaDistance);
}
void Camera::SetTarget(const glm::vec3& newTarget)
{
    orbitalCamera.SetTarget(newTarget);
}
const glm::mat4& Camera::GetViewMatrix() const
{
    return orbitalCamera.view;
}