#include "ArHeaders.h"


struct Vertex
{
    glm::vec3 position;
    glm::vec3 color;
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