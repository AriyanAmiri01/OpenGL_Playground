#include "MyGeoFactory/GeoFactory.h"


MeshData GeoFactory::CreateCube(float size)
{
    MeshData mesh;

    const float h = size * 0.5f;

    // Cube vertices
    const glm::vec3 positions[] =
    {
        // Front face
        {-h, -h,  h},
        { h, -h,  h},
        { h,  h,  h},
        {-h,  h,  h},

        // Back face
        { h, -h, -h},
        {-h, -h, -h},
        {-h,  h, -h},
        { h,  h, -h},

        // Left face
        {-h, -h, -h},
        {-h, -h,  h},
        {-h,  h,  h},
        {-h,  h, -h},

        // Right face
        { h, -h,  h},
        { h, -h, -h},
        { h,  h, -h},
        { h,  h,  h},

        // Top face
        {-h,  h,  h},
        { h,  h,  h},
        { h,  h, -h},
        {-h,  h, -h},

        // Bottom face
        {-h, -h, -h},
        { h, -h, -h},
        { h, -h,  h},
        {-h, -h,  h}
    };

    // Generate vertices
    for (const auto& position : positions)
    {
        mesh.vertices.push_back({
            position,
            glm::vec3(1.0f, 1.0f, 1.0f)
            });
    }

    // Generate indices
    for (unsigned int face = 0; face < 6; ++face)
    {
        unsigned int offset = face * 4;

        mesh.indices.push_back(offset + 0);
        mesh.indices.push_back(offset + 1);
        mesh.indices.push_back(offset + 2);

        mesh.indices.push_back(offset + 2);
        mesh.indices.push_back(offset + 3);
        mesh.indices.push_back(offset + 0);
    }

    return mesh;
}