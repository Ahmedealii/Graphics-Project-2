#pragma once

#include "audio/Audio.h"
#include "core/Input.h"
#include "core/Shader.h"
#include "scene/SceneManager.h"

#include <glm/glm.hpp>

class Lighting
{
public:
    void handleInput(const Input& input, Audio& audio);
    void update(float deltaTime);
    void setHorrorMode(bool enabled);
    void apply(const Shader& shader, SceneId activeScene, const glm::vec3& cameraPos, const glm::vec3& cameraForward) const;

private:
    int dirMode = 0;
    int pointMode = 0;
    int spotMode = 0;
    bool horrorEnabled = false;
    float animationTime = 0.0f;

    void applyDirectionalLight(const Shader& shader) const;
    void applyPointLight(const Shader& shader, SceneId activeScene) const;
    void applySpotLight(const Shader& shader, const glm::vec3& cameraPos, const glm::vec3& cameraForward) const;
    float horrorFlicker() const;
};