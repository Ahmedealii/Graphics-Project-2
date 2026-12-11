#include "interaction/InteractionManager.h"

#include <GLFW/glfw3.h>

#include <algorithm>

namespace
{
    bool hasLineOfSight(const glm::vec3& from, const glm::vec3& to, const std::vector<RoomBounds>& roomInteriors)
    {
        const float stepLength = 0.02f;
        glm::vec2 start(from.x, from.z);
        glm::vec2 end(to.x, to.z);
        int steps = std::max(1, static_cast<int>(glm::length(end - start) / stepLength));
        for (int step = 0; step <= steps; ++step)
        {
            glm::vec2 point = glm::mix(start, end, float(step) / steps);
            if (!isInsideAny(roomInteriors, point.x, point.y))
                return false;
        }
        return true;
    }
}

void InteractionManager::addObject(const InteractiveObject& object)
{
    items.push_back(object);
}

void InteractionManager::clear()
{
    items.clear();
}

void InteractionManager::handleInput(const Input& input,
    int activeSceneId,
    const glm::vec3& playerPosition,
    const glm::vec3& playerForward,
    const std::vector<RoomBounds>& roomInteriors,
    const CameraFlyCallback& onCameraFly)
{
    if (!input.wasPressed(GLFW_KEY_E))
        return;

    for (const InteractiveObject& item : items)
    {
        if (item.isAnimating())
            return;
    }

    InteractiveObject* best = nullptr;
    float bestFacing = -2.0f;
    for (InteractiveObject& item : items)
    {
        if (!item.canTrigger(activeSceneId, playerPosition, playerForward))
            continue;
        if (!hasLineOfSight(playerPosition, item.position(), roomInteriors))
            continue;
        glm::vec3 toObject = item.position() - playerPosition;
        toObject.y = 0.0f;
        float facing = glm::length(toObject) > 0.0001f ? glm::dot(glm::normalize(toObject), playerForward) : 1.0f;
        if (facing > bestFacing)
        {
            bestFacing = facing;
            best = &item;
        }
    }

    if (!best)
        return;
    best->trigger();
    if (onCameraFly)
        onCameraFly(best->cameraPosition(), best->position(), best->animationDuration());
}

void InteractionManager::update(float deltaTime, const CameraReturnCallback& onCameraReturn)
{
    for (InteractiveObject& item : items)
        item.update(deltaTime, onCameraReturn);
}

void InteractionManager::resetAll()
{
    for (InteractiveObject& item : items)
        item.reset();
}