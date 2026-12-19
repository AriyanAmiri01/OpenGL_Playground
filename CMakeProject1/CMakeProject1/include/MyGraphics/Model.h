#pragma once

#include "ArHeaders.h"

class Model
{
public:
    explicit Model(const std::string& path);

    void Draw() const;

private:
    void LoadModel(const std::string& path);                // @brief: reads the model's file from disk
    void ProcessNode(aiNode* node,const aiScene* scene);    // @brief: process mesh's tree 
    Mesh ProcessMesh(aiMesh* mesh,const aiScene* scene);    // @brief: converts assimp's datainto our MeshData

private:
    std::vector<Mesh> meshes;
};