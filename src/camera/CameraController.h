#pragma once

#include "core/Input.h"
#include "player/Player.h"
#include "scene/SceneManager.h"
#include "ui/ViewButtons.h"

#include <glm/glm.hpp>

#include <optional>
#include <vector>

class CameraController
{
public:
    void handleViewButtonPress(ViewButton pressed, ViewButtons& uiButtons);
    void handleInput(const Input& input, ViewButtons& uiButtons);
    void update(float deltaTime);

    void flyTo(const glm::vec3& targetCameraPos, const glm::vec3& targetLookAt, float duration);
    void returnFromFly();
    void cancelFly();

    void setHorrorMode(bool enabled);
    bool isFlying() const { return flyActive || returning; }
    bool isFirstPerson() const;

    glm::mat4 viewMatrix(const Player& player, SceneId activeScene, const std::vector<RoomBounds>& walkableAreas) const;
    ViewButton currentViewMode() const { return viewMode; }
    std::optional<glm::vec3> screenMoveForward() const;
    glm::vec4 roomClipPlane(SceneId activeScene) const;

private:
    ViewButton viewMode = ViewButton::Perspective;
    bool thirdPerson = false;
    bool horrorEnabled = false;
    float shakeTime = 0.0f;

    bool flyActive = false;
    bool returning = false;
    float flyElapsed = 0.0f;
    float returnElapsed = 0.0f;
    glm::vec3 flyTargetPos{0.0f};
    glm::vec3 flyLookTarget{0.0f};

    void baseCameraFor(const Player& player, SceneId activeScene, const std::vector<RoomBounds>& walkableAreas, glm::vec3& outPos, glm::vec3& outTarget, glm::vec3& outUp) const;
};
