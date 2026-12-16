#include "ArHeaders.h"


struct Vertex
{
    glm::vec3 position;

};

struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};