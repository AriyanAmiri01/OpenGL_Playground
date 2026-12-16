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