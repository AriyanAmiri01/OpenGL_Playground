#pragma once

#include "ArHeaders.h"





class Mesh
{
public:
    explicit Mesh(const MeshData& data);
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;
    ~Mesh();

    void Draw() const;

private:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;

    GLsizei indexCount = 0;

    void SetupMesh(const MeshData& data);
    void Release();
};