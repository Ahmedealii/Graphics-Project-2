#include "interaction/InteractiveObject.h"

#include <cmath>

InteractiveObject::InteractiveObject(const InteractiveObjectConfig& objectConfig)
{
    config = objectConfig;
}

bool InteractiveObject::canTrigger(int activeSceneId, const glm::vec3& playerPosition, const glm::vec3& playerForward) const
{
    if (animating)
        return false;
    if (config.sceneId != activeSceneId)
        return false;

    glm::vec3 toObject = config.position - playerPosition;
    toObject.y = 0.0f;
    float distance = glm::length(toObject);
    if (distance > config.triggerDistance)
        return false;
    if (distance < 0.0001f)
        return true;

    glm::vec3 forwardDirection = glm::normalize(playerForward);
    glm::vec3 objectDirection = toObject / distance;
    float cosine = glm::clamp(glm::dot(forwardDirection, objectDirection), -1.0f, 1.0f);
    float angleDegrees = glm::degrees(std::acos(cosine));
    return angleDegrees <= config.viewingAngleDegrees;
}

void InteractiveObject::start()
{
    animating = true;
    elapsedTime = 0.0f;
}

bool InteractiveObject::update(float deltaTime)
{
    if (!animating)
        return false;

    elapsedTime += deltaTime;
    if (elapsedTime >= config.animationDuration)
    {
        stop();
        return true;
    }
    return false;
}

void InteractiveObject::stop()
{
    animating = false;
    elapsedTime = 0.0f;
}

float InteractiveObject::progress() const
{
    float value = elapsedTime / config.animationDuration;
    if (value > 1.0f)
        value = 1.0f;
    return value;
}
