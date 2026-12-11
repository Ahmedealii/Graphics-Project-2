#pragma once

#include "core/Input.h"
#include "interaction/InteractiveObject.h"
#include "scene/RoomBounds.h"

#include <glm/glm.hpp>

#include <functional>
#include <vector>

class InteractionManager
{
public:
    using CameraFlyCallback = std::function<void(const glm::vec3& cameraPosition, const glm::vec3& targetPosition, float duration)>;
    using CameraReturnCallback = std::function<void()>;

    void addObject(const InteractiveObject& object);
    void clear();

    void handleInput(const Input& input,
        int activeSceneId,
        const glm::vec3& playerPosition,
        const glm::vec3& playerForward,
        const std::vector<RoomBounds>& roomInteriors,
        const CameraFlyCallback& onCameraFly);
    void update(float deltaTime, const CameraReturnCallback& onCameraReturn);
    void resetAll();

    const std::vector<InteractiveObject>& objects() const { return items; }

private:
    std::vector<InteractiveObject> items;
};