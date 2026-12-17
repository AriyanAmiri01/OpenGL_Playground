#include "MyGraphics/Mesh.h"
#include <cstddef>

Mesh::Mesh(const MeshData& data)
{
    SetupMesh(data);
}

void Mesh::SetupMesh(const MeshData& data)
{
    indexCount = static_cast<GLsizei>(data.indices.size());

    // Generate GPU objects
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // Bind VAO
    glBindVertexArray(VAO);

    // Upload vertices
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        data.vertices.size() * sizeof(Vertex),
        data.vertices.data(),
        GL_STATIC_DRAW
    );

    // Upload indices
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        data.indices.size() * sizeof(unsigned int),
        data.indices.data(),
        GL_STATIC_DRAW
    );

    // Configure vertex attributes
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, position))
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, color))
    );

    glEnableVertexAttribArray(1);
    // Unbind VAO
    glBindVertexArray(0);
}

void Mesh::Draw() const
{
    glBindVertexArray(VAO);

    glDrawElements(
        GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_INT,
        nullptr
    );

    glBindVertexArray(0);
}

Mesh::~Mesh()
{
    Release();
}

Mesh::Mesh(Mesh&& other) noexcept
{
    VAO = other.VAO;
    VBO = other.VBO;
    EBO = other.EBO;

    indexCount = other.indexCount;

    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;

    other.indexCount = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this == &other)
        return *this;

    Release();

    VAO = other.VAO;
    VBO = other.VBO;
    EBO = other.EBO;

    indexCount = other.indexCount;

    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;
    other.indexCount = 0;

    return *this;
}

void Mesh::Release()
{
    if (VAO != 0)
        glDeleteVertexArrays(1, &VAO);

    if (VBO != 0)
        glDeleteBuffers(1, &VBO);

    if (EBO != 0)
        glDeleteBuffers(1, &EBO);

    VAO = 0;
    VBO = 0;
    EBO = 0;

    indexCount = 0;
}