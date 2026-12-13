#pragma once

#include <glm/glm.hpp>

enum class InteractionId
{
    PcMonitor,
    ServerRack,
    OfficeChair,
    ExamPapers,
    Centrifuge,
    PillBottle,
    Flask,
    FumeHood
};

struct InteractiveObjectConfig
{
    InteractionId id = InteractionId::PcMonitor;
    int sceneId = 1;
    glm::vec3 position = glm::vec3(0.0f);
    float triggerDistance = 3.0f;
    float viewingAngleDegrees = 45.0f;
    glm::vec3 cameraPosition = glm::vec3(0.0f, 1.5f, 2.0f);
    float animationDuration = 2.5f;
};

class InteractiveObject
{
public:
    InteractiveObject(const InteractiveObjectConfig& config);

    bool canTrigger(int activeSceneId, const glm::vec3& playerPosition, const glm::vec3& playerForward) const;
    void start();
    bool update(float deltaTime);
    void stop();

    bool isAnimating() const { return animating; }
    float progress() const;
    InteractionId id() const { return config.id; }
    int sceneId() const { return config.sceneId; }
    glm::vec3 position() const { return config.position; }
    glm::vec3 cameraPosition() const { return config.cameraPosition; }
    float animationDuration() const { return config.animationDuration; }

private:
    InteractiveObjectConfig config;
    bool animating = false;
    float elapsedTime = 0.0f;
};
