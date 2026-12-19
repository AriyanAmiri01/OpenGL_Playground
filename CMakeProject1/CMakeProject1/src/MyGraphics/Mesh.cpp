#include "MyGraphics/Mesh.h"
#include <cstddef>

Mesh::Mesh(const MeshData& data)
{
    SetupMesh(data);
}

void Mesh::SetupMesh(const MeshData& data)
{
    // VAO configuration
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);


    // VBO configuration
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,data.vertices.size() * sizeof(Vertex),data.vertices.data(),GL_STATIC_DRAW);


    // EBO configuration
    indexCount = static_cast<GLsizei>(data.indices.size());
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(unsigned int), data.indices.data(), GL_STATIC_DRAW);

    // Location0_Pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(0);

    // Location1_Color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, color)));
    glEnableVertexAttribArray(1);

    // Location2_Normal
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(2);

    // Location3_TextureCoordinates
    glVertexAttribPointer( 3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, texCoords)));
    glEnableVertexAttribArray(3);

    // Unbide VAO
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