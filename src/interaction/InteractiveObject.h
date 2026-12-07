#pragma once

#include "core/Transform.h"

#include <glm/glm.hpp>

#include <functional>

enum class InteractionAnimationType
{
    Scale,
    Move
};

struct InteractiveObjectConfig
{
    glm::vec3 position{ 0.0f };
    float triggerDistance = 3.0f;
    float viewingAngleDegrees = 45.0f;
    glm::vec3 cameraPosition{ 0.0f, 1.5f, 2.0f };
    InteractionAnimationType animationType = InteractionAnimationType::Scale;
    glm::vec3 targetScale{ 1.5f };
    glm::vec3 moveOffset{ 0.0f, 1.0f, 0.0f };
    float animationDuration = 2.0f;
};

class InteractiveObject
{
public:
    explicit InteractiveObject(const InteractiveObjectConfig& config);

    bool canTrigger(const glm::vec3& playerPosition, const glm::vec3& playerForward) const;
    void trigger();
    void update(float deltaTime, const std::function<void()>& onFinished = nullptr);
    void reset();

    bool isAnimating() const { return animating; }
    const glm::vec3& position() const { return config.position; }
    const glm::vec3& cameraPosition() const { return config.cameraPosition; }
    float animationDuration() const { return config.animationDuration; }
    const Transform& currentTransform() const { return transform; }
    void setBaseTransform(const Transform& base);

private:
    InteractiveObjectConfig config;
    Transform baseTransform;
    Transform transform;
    bool animating = false;
    float elapsedTime = 0.0f;

    void applyAnimation(float progress);
};