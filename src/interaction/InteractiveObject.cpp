#include "interaction/InteractiveObject.h"

#include <algorithm>
#include <cmath>

InteractiveObject::InteractiveObject(const InteractiveObjectConfig& config)
    : config(config)
{
    baseTransform.position = config.position;
    transform = baseTransform;
}

void InteractiveObject::setBaseTransform(const Transform& base)
{
    baseTransform = base;
    if (!animating)
        transform = baseTransform;
}

bool InteractiveObject::canTrigger(int activeSceneId, const glm::vec3& playerPosition, const glm::vec3& playerForward) const
{
    if (animating || config.sceneId != activeSceneId)
        return false;

    glm::vec3 toObject = config.position - playerPosition;
    toObject.y = 0.0f;
    float distance = glm::length(toObject);
    if (distance > config.triggerDistance)
        return false;
    if (distance < 0.0001f)
        return true;

    float forwardLength = glm::length(playerForward);
    if (forwardLength < 0.0001f)
        return false;

    glm::vec3 forwardDir = playerForward / forwardLength;
    glm::vec3 toObjectDir = toObject / distance;
    float dot = glm::clamp(glm::dot(forwardDir, toObjectDir), -1.0f, 1.0f);
    float angleDegrees = glm::degrees(std::acos(dot));
    return angleDegrees <= config.viewingAngleDegrees;
}

void InteractiveObject::trigger()
{
    animating = true;
    elapsedTime = 0.0f;
}

void InteractiveObject::update(float deltaTime, const std::function<void()>& onFinished)
{
    if (!animating)
        return;

    elapsedTime += deltaTime;
    float duration = std::max(config.animationDuration, 0.001f);
    float progress = std::min(elapsedTime / duration, 1.0f);
    applyAnimation(progress);

    if (elapsedTime >= duration)
    {
        reset();
        if (onFinished)
            onFinished();
    }
}

void InteractiveObject::reset()
{
    animating = false;
    elapsedTime = 0.0f;
    transform = baseTransform;
    if (config.onCustomReset)
        config.onCustomReset();
}

void InteractiveObject::applyAnimation(float progress)
{
    float pulse = std::sin(progress * 3.14159265f);
    if (config.animationType == InteractionAnimationType::Scale)
        transform.scale = glm::mix(baseTransform.scale, config.targetScale, pulse);
    else if (config.animationType == InteractionAnimationType::Move)
        transform.position = baseTransform.position + config.moveOffset * pulse;
    else if (config.animationType == InteractionAnimationType::Rotate)
        transform.rotationDegrees = baseTransform.rotationDegrees + config.rotationOffset * progress;
    else if (config.onCustomUpdate)
        config.onCustomUpdate(progress);
}