#include "core/Model.h"
#include "core/Paths.h"
#include "core/Shader.h"

#include <glad/glad.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <filesystem>
#include <iostream>

Model::Model(const std::string& relativePath)
    : modelPath(relativePath),
      folder(std::filesystem::path(projectPath(relativePath)).parent_path().string()),
      missingTexture(Texture::fromColor(255, 0, 255))
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(projectPath(relativePath),
        aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices | aiProcess_PreTransformVertices);

    if (!scene || !scene->mRootNode || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE))
    {
        std::cerr << "Missing or broken model file: " << relativePath << "\n";
        return;
    }

    for (unsigned int i = 0; i < scene->mNumMeshes; i++)
        meshes.push_back(createMesh(scene->mMeshes[i], scene));
}

void beginGlassPass()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
}

void endGlassPass()
{
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Model::draw(const Shader& shader, const Transform& transform) const
{
    draw(shader, transform, RenderPass::Solid);
    beginGlassPass();
    draw(shader, transform, RenderPass::Glass);
    endGlassPass();
}

void Model::draw(const Shader& shader, const Transform& transform, RenderPass pass) const
{
    shader.setMat4("model", transform.matrix());
    bool drawingGlass = pass == RenderPass::Glass;
    for (int i = 0; i < (int)meshes.size(); i++)
    {
        if (meshes[i]->isTransparent() == drawingGlass)
            meshes[i]->draw(shader);
    }
}

std::unique_ptr<Mesh> Model::createMesh(const aiMesh* sourceMesh, const aiScene* scene)
{
    std::vector<Vertex> vertices(sourceMesh->mNumVertices);
    for (unsigned int i = 0; i < sourceMesh->mNumVertices; i++)
    {
        const aiVector3D& position = sourceMesh->mVertices[i];
        vertices[i].position = {position.x, position.y, position.z};

        if (sourceMesh->HasNormals())
        {
            const aiVector3D& normal = sourceMesh->mNormals[i];
            vertices[i].normal = {normal.x, normal.y, normal.z};
        }

        if (sourceMesh->HasTextureCoords(0))
        {
            const aiVector3D& texCoord = sourceMesh->mTextureCoords[0][i];
            vertices[i].texCoord = {texCoord.x, texCoord.y};
        }
    }

    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < sourceMesh->mNumFaces; i++)
    {
        const aiFace& face = sourceMesh->mFaces[i];
        indices.insert(indices.end(), face.mIndices, face.mIndices + face.mNumIndices);
    }

    const aiMaterial* material = scene->mMaterials[sourceMesh->mMaterialIndex];
    return std::make_unique<Mesh>(vertices, indices, diffuseTextureFor(material, scene));
}

const Texture* Model::diffuseTextureFor(const aiMaterial* material, const aiScene* scene)
{
    aiString texturePath;
    bool hasTexture = material->GetTexture(aiTextureType_DIFFUSE, 0, &texturePath) == AI_SUCCESS
                   || material->GetTexture(aiTextureType_BASE_COLOR, 0, &texturePath) == AI_SUCCESS;
    if (!hasTexture)
    {
        std::cerr << "No texture on part of model " << modelPath << " (shown in magenta)\n";
        return missingTexture.get();
    }

    std::string key = texturePath.C_Str();
    if (textures.count(key) > 0)
    {
        if (textures[key] == nullptr)
            return missingTexture.get();
        return textures[key].get();
    }

    textures[key] = loadTexture(key, scene);
    if (textures[key] == nullptr)
    {
        std::cerr << "Missing texture " << key << " for model " << modelPath << " (shown in magenta)\n";
        return missingTexture.get();
    }
    return textures[key].get();
}

std::unique_ptr<Texture> Model::loadTexture(const std::string& texturePath, const aiScene* scene) const
{
    if (const aiTexture* embedded = scene->GetEmbeddedTexture(texturePath.c_str()))
    {
        if (embedded->mHeight != 0)
            return nullptr;
        return Texture::fromMemory(reinterpret_cast<const unsigned char*>(embedded->pcData), embedded->mWidth);
    }

    namespace fs = std::filesystem;
    fs::path asWritten = fs::path(folder) / texturePath;
    std::unique_ptr<Texture> texture = Texture::fromFile(asWritten.string());
    if (texture != nullptr)
        return texture;

    fs::path fileNameOnly = fs::path(folder) / fs::path(texturePath).filename();
    return Texture::fromFile(fileNameOnly.string());
}
