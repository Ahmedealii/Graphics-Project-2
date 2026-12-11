#pragma once

#include "core/Input.h"
#include "interaction/InteractiveObject.h"
#include "scene/RoomBounds.h"
#include "scene/SceneManager.h"

#include <glm/glm.hpp>

#include <vector>

class InteractionManager
{
public:
    InteractionManager();

    InteractiveObject* tryTrigger(const Input& input,
        int activeSceneId,
        const glm::vec3& playerPosition,
        const glm::vec3& playerForward,
        const std::vector<RoomBounds>& roomInteriors);
    bool update(float deltaTime, SceneManager& scenes);
    void resetAll(SceneManager& scenes);

private:
    std::vector<InteractiveObject> objects;

    void addObject(InteractionId id, int sceneId, glm::vec3 position, float triggerDistance, float viewingAngleDegrees, glm::vec3 cameraPosition, float duration);
    bool isAnyAnimating() const;
    void applyEffect(InteractionId id, float progress, SceneManager& scenes);
    void resetEffect(InteractionId id, SceneManager& scenes);
};
