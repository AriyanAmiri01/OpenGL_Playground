#include "MyGraphics/Model.h"



Model::Model(const std::string& path)
{
    LoadModel(path);
}


void Model::Draw() const
{
    for (const Mesh& mesh : meshes)
    {
        mesh.Draw();
    }
}

void Model::LoadModel(const std::string& path)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_FlipUVs
    );

    if (!scene ||
        !scene->mRootNode ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE))
    {
        std::cerr << "ASSIMP ERROR: "
            << importer.GetErrorString()
            << std::endl;

        return;
    }

    ProcessNode(scene->mRootNode, scene);
}



void Model::ProcessNode(
    aiNode* node,
    const aiScene* scene
)
{
    // Process every mesh belonging to this node
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];

        meshes.push_back(ProcessMesh(mesh, scene));
    }

    // Process child nodes recursively
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        ProcessNode(node->mChildren[i], scene);
    }
}


Mesh Model::ProcessMesh(
    aiMesh* mesh,
    const aiScene* scene
)
{
    MeshData data;

    // Extract vertices
    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex vertex;

        // Position
        vertex.position = glm::vec3(
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        );

        // Color
        vertex.color = glm::vec3(1.0f);

        // Normal
        if (mesh->HasNormals())
        {
            vertex.normal = glm::vec3(
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            );
        }

        // Texture coordinates
        if (mesh->HasTextureCoords(0))
        {
            vertex.texCoords = glm::vec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            );
        }

        data.vertices.push_back(vertex);
    }

    // Extract indices
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++)
        {
            data.indices.push_back(face.mIndices[j]);
        }
    }

    return Mesh(data);
}