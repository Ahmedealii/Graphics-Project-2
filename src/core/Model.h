#pragma once

#include "core/Mesh.h"
#include "core/Texture.h"
#include "core/Transform.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

enum class RenderPass
{
    Solid,
    Glass
};

void beginGlassPass();
void endGlassPass();

struct aiMaterial;
struct aiMesh;
struct aiScene;

class Model
{
public:
    explicit Model(const std::string& relativePath);

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    void draw(const Shader& shader, const Transform& transform) const;
    void draw(const Shader& shader, const Transform& transform, RenderPass pass) const;
    bool isLoaded() const { return !meshes.empty(); }

private:
    std::string modelPath;
    std::string folder;
    std::vector<std::unique_ptr<Mesh>> meshes;
    std::map<std::string, std::unique_ptr<Texture>> textures;
    std::unique_ptr<Texture> missingTexture;

    std::unique_ptr<Mesh> createMesh(const aiMesh* sourceMesh, const aiScene* scene);
    const Texture* diffuseTextureFor(const aiMaterial* material, const aiScene* scene);
    std::unique_ptr<Texture> loadTexture(const std::string& texturePath, const aiScene* scene) const;
};
