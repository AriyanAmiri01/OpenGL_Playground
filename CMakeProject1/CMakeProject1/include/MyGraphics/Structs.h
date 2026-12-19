#include "ArHeaders.h"


struct Vertex
{
    glm::vec3 position{ 0.0f };
    glm::vec3 normal{ 0.0f, 1.0f, 0.0f };
    glm::vec2 texCoords{ 0.0f };
    glm::vec3 color{ 1.0f };
};


struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

struct Transform {
    glm::vec3 position{ 0.0f };
    glm::vec3 rotation{ 0.0f };
    glm::vec3 scale{ 1.0f };

    glm::mat4 GetModelMatrix() const
    {
        glm::mat4 model(1.0f);

        model = glm::translate(model, position);

        model = glm::rotate(
            model,
            glm::radians(rotation.x),
            glm::vec3(1.0f, 0.0f, 0.0f)
        );

        model = glm::rotate(
            model,
            glm::radians(rotation.y),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        model = glm::rotate(
            model,
            glm::radians(rotation.z),
            glm::vec3(0.0f, 0.0f, 1.0f)
        );

        model = glm::scale(model, scale);

        return model;
    }
};




struct ProjectionMatrix
{
    float fov = 45.0f;
    float aspectRatio = 16.0f / 9.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    glm::mat4 projection{ 1.0f };

    void Update()
    {
        projection = glm::perspective(
            glm::radians(fov),
            aspectRatio,
            nearPlane,
            farPlane
        );
    }
};


struct OrbitalCamera {
    // Prevent camera from rolling back
    static constexpr float MIN_PITCH = -89.0f;
    static constexpr float MAX_PITCH = 89.0f;

    // Orbital parameters
    float yaw = 0.0f;
    float pitch = 0.0f;
    float distance = 3.0f;
    float minDistance = 0.5f;
    float maxDistance = 50.0f;
    glm::vec3 target{ 0.0f, 0.0f, 0.0f };

    // Camera matrices
    glm::mat4 view{ 1.0f };

    // Calculates the camera position and orientation, then updates the view matrix.
    void Update()
    {
        pitch = glm::clamp(pitch, MIN_PITCH, MAX_PITCH);

        distance = glm::clamp(
            distance, minDistance, maxDistance
        );

        float yawRad = glm::radians(yaw);
        float pitchRad = glm::radians(pitch);

        glm::vec3 offset;

        offset.x = distance * cos(pitchRad) * sin(yawRad);
        offset.y = distance * sin(pitchRad);
        offset.z = distance * cos(pitchRad) * cos(yawRad);

        glm::vec3 cameraPosition = target + offset;

        view = glm::lookAt(
            cameraPosition,
            target,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );
    }

    // Input receiving
    void Rotate(float deltaYaw, float deltaPitch)
    {
        yaw += deltaYaw;
        pitch += deltaPitch;

        Update();
    }
    void Zoom(float deltaDistance)
    {
        distance -= deltaDistance;

        Update();
    }
    void SetTarget(const glm::vec3& newTarget)
    {
        target = newTarget;

        Update();
    }
};