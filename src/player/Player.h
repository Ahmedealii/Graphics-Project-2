#pragma once

#include "audio/Audio.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"
#include "scene/SceneManager.h"

#include <glm/glm.hpp>

#include <vector>

class Player
{
public:
    Player();

    void resetForScene(SceneId scene);
    void update(const Input& input, float deltaTime, const std::vector<RoomBounds>& walkableAreas, Audio& audio, bool useScreenDirection, glm::vec3 screenForward);
    void draw(const Shader& shader) const;

    const glm::vec3& position() const { return playerPos; }
    glm::vec3 eyePosition() const { return playerPos + glm::vec3(0.0f, 1.58f, 0.0f); }
    glm::vec3 horizontalForward() const;
    glm::vec3 lookDirection() const;
    float yaw() const { return yawDegrees; }
    float pitch() const { return pitchDegrees; }

private:
    Model torsoModel;
    Model leftLegModel;
    Model rightLegModel;
    Model leftArmModel;
    Model rightArmModel;

    glm::vec3 playerPos{ -7.3f, 0.0f, 0.0f };
    float yawDegrees = 0.0f;
    float pitchDegrees = 0.0f;
    float walkPhase = 0.0f;
    float walkBlend = 0.0f;
    float stepSoundTimer = 0.0f;
    float bumpSoundTimer = 0.0f;

    glm::vec3 rightVector() const;
    float wrapAngle(float degrees) const;
    void turnBodyToward(const glm::vec3& direction, float deltaTime);
    void drawLimb(const Shader& shader, const Model& limb, float pivotX, float pivotY, float swingDegrees) const;
};