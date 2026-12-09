#include "interaction/InteractionManager.h"

#include <GLFW/glfw3.h>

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
    const CameraFlyCallback& onCameraFly)
{
    if (!input.wasPressed(GLFW_KEY_E))
        return;

    for (const InteractiveObject& item : items)
    {
        if (item.isAnimating())
            return;
    }

    for (InteractiveObject& item : items)
    {
        if (item.canTrigger(activeSceneId, playerPosition, playerForward))
        {
            item.trigger();
            if (onCameraFly)
                onCameraFly(item.cameraPosition(), item.position(), item.animationDuration());
            return;
        }
    }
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