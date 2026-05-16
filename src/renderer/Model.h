#pragma once

#include <string>
#include <vector>

#include "renderer/Mesh.h"

class Shader;

class Model
{
public:
    explicit Model(const std::string& path);

    void Draw(const Shader& shader) const;

    bool IsLoaded() const;
    const std::string& GetPath() const;

private:
    std::vector<Mesh> meshes_;
    std::string path_;
    bool loaded_ = false;

    void LoadModel(const std::string& path);
    void ProcessNode(struct aiNode* node, const struct aiScene* scene);
    Mesh ProcessMesh(struct aiMesh* mesh, const struct aiScene* scene);
};