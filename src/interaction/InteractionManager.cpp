#include "interaction/InteractionManager.h"

#include <GLFW/glfw3.h>

#include <cmath>

static const float PI = 3.14159265f;

static bool hasLineOfSight(const glm::vec3& from, const glm::vec3& to, const std::vector<RoomBounds>& roomInteriors)
{
    const float stepLength = 0.02f;
    glm::vec2 start(from.x, from.z);
    glm::vec2 end(to.x, to.z);
    int steps = (int)(glm::length(end - start) / stepLength);
    if (steps < 1)
        steps = 1;

    for (int step = 0; step <= steps; step++)
    {
        glm::vec2 point = glm::mix(start, end, (float)step / steps);
        if (!isInsideAny(roomInteriors, point.x, point.y))
            return false;
    }
    return true;
}

InteractionManager::InteractionManager()
{
    addObject(InteractionId::PcMonitor, 1, glm::vec3(-1.35f, 0.95f, -3.63f), 3.0f, 45.0f, glm::vec3(-1.35f, 1.25f, -4.55f), 2.5f);
    addObject(InteractionId::ServerRack, 1, glm::vec3(-4.22f, 0.95f, -2.25f), 3.2f, 50.0f, glm::vec3(-2.5f, 1.3f, -2.25f), 2.5f);
    addObject(InteractionId::OfficeChair, 1, glm::vec3(1.35f, 0.6f, -4.42f), 2.6f, 45.0f, glm::vec3(0.35f, 1.45f, -5.3f), 2.5f);
    addObject(InteractionId::ExamPapers, 1, glm::vec3(-1.88f, 0.8f, -3.9f), 2.4f, 45.0f, glm::vec3(-1.88f, 1.45f, -2.85f), 2.5f);
    addObject(InteractionId::Centrifuge, 2, glm::vec3(3.15f, 1.02f, 1.6f), 3.0f, 45.0f, glm::vec3(2.1f, 1.45f, 1.6f), 2.5f);
    addObject(InteractionId::PillBottle, 2, glm::vec3(-3.15f, 1.0f, -3.2f), 3.2f, 50.0f, glm::vec3(-1.9f, 1.35f, -3.2f), 2.5f);
    addObject(InteractionId::Flask, 2, glm::vec3(-3.15f, 1.2f, 1.4f), 2.6f, 45.0f, glm::vec3(-2.45f, 1.4f, 1.4f), 3.0f);
    addObject(InteractionId::FumeHood, 2, glm::vec3(-2.77f, 1.35f, -5.65f), 3.0f, 50.0f, glm::vec3(-1.0f, 1.6f, -5.65f), 2.5f);
}

void InteractionManager::addObject(InteractionId id, int sceneId, glm::vec3 position, float triggerDistance, float viewingAngleDegrees, glm::vec3 cameraPosition, float duration)
{
    InteractiveObjectConfig config;
    config.id = id;
    config.sceneId = sceneId;
    config.position = position;
    config.triggerDistance = triggerDistance;
    config.viewingAngleDegrees = viewingAngleDegrees;
    config.cameraPosition = cameraPosition;
    config.animationDuration = duration;
    objects.push_back(InteractiveObject(config));
}

bool InteractionManager::isAnyAnimating() const
{
    for (int i = 0; i < (int)objects.size(); i++)
    {
        if (objects[i].isAnimating())
            return true;
    }
    return false;
}

InteractiveObject* InteractionManager::tryTrigger(const Input& input,
    int activeSceneId,
    const glm::vec3& playerPosition,
    const glm::vec3& playerForward,
    const std::vector<RoomBounds>& roomInteriors)
{
    if (!input.wasPressed(GLFW_KEY_E))
        return nullptr;
    if (isAnyAnimating())
        return nullptr;

    InteractiveObject* best = nullptr;
    float bestFacing = -2.0f;
    for (int i = 0; i < (int)objects.size(); i++)
    {
        InteractiveObject& object = objects[i];
        if (!object.canTrigger(activeSceneId, playerPosition, playerForward))
            continue;
        if (!hasLineOfSight(playerPosition, object.position(), roomInteriors))
            continue;

        glm::vec3 toObject = object.position() - playerPosition;
        toObject.y = 0.0f;
        float facing = 1.0f;
        if (glm::length(toObject) > 0.0001f)
            facing = glm::dot(glm::normalize(toObject), playerForward);

        if (facing > bestFacing)
        {
            bestFacing = facing;
            best = &object;
        }
    }

    if (best != nullptr)
        best->start();
    return best;
}

bool InteractionManager::update(float deltaTime, SceneManager& scenes)
{
    bool finished = false;
    for (int i = 0; i < (int)objects.size(); i++)
    {
        InteractiveObject& object = objects[i];
        if (!object.isAnimating())
            continue;

        if (object.update(deltaTime))
        {
            resetEffect(object.id(), scenes);
            finished = true;
        }
        else
        {
            applyEffect(object.id(), object.progress(), scenes);
        }
    }
    return finished;
}

void InteractionManager::resetAll(SceneManager& scenes)
{
    for (int i = 0; i < (int)objects.size(); i++)
    {
        objects[i].stop();
        resetEffect(objects[i].id(), scenes);
    }
}

void InteractionManager::applyEffect(InteractionId id, float progress, SceneManager& scenes)
{
    float pulse = std::sin(progress * PI);

    switch (id)
    {
    case InteractionId::PcMonitor:
        scenes.scene1().pcMonitorEmissive = glm::vec3(0.25f, 0.75f, 1.0f) * pulse;
        break;

    case InteractionId::ServerRack:
        scenes.scene1().serverRackDoorTransform.position.z = -2.25f + 0.70f * pulse;
        break;

    case InteractionId::OfficeChair:
    {
        float smooth = progress * progress * (3.0f - 2.0f * progress);
        scenes.scene1().labChairTransform.rotationDegrees.y = 720.0f * smooth;
        break;
    }

    case InteractionId::ExamPapers:
        scenes.scene1().examPapersTransform.scale = glm::vec3(1.0f + 0.4f * pulse, 1.0f + 9.0f * pulse, 1.0f + 0.4f * pulse);
        break;

    case InteractionId::Centrifuge:
        scenes.scene2().centrifugeTransform.rotationDegrees.y = 1080.0f * progress;
        break;

    case InteractionId::PillBottle:
        scenes.scene2().pillBottleTransform.scale = glm::vec3(1.0f + 2.5f * pulse);
        break;

    case InteractionId::Flask:
    {
        glm::vec3 green(0.1f, 0.9f, 0.25f);
        glm::vec3 purple(0.7f, 0.1f, 0.9f);
        glm::vec3 blue(0.1f, 0.35f, 1.0f);
        glm::vec3 color;
        if (progress < 0.5f)
            color = glm::mix(green, purple, progress * 2.0f);
        else
            color = glm::mix(purple, blue, progress * 2.0f - 1.0f);
        scenes.scene2().flaskLiquidEmissive = color * pulse;
        break;
    }

    case InteractionId::FumeHood:
        scenes.scene2().fumeHoodSashTransform.position.y = 0.6f * pulse;
        break;
    }
}

void InteractionManager::resetEffect(InteractionId id, SceneManager& scenes)
{
    switch (id)
    {
    case InteractionId::PcMonitor:
        scenes.scene1().pcMonitorEmissive = glm::vec3(0.0f);
        break;
    case InteractionId::ServerRack:
        scenes.scene1().serverRackDoorTransform.position.z = -2.25f;
        break;
    case InteractionId::OfficeChair:
        scenes.scene1().labChairTransform.rotationDegrees.y = 0.0f;
        break;
    case InteractionId::ExamPapers:
        scenes.scene1().examPapersTransform.scale = glm::vec3(1.0f);
        break;
    case InteractionId::Centrifuge:
        scenes.scene2().centrifugeTransform.rotationDegrees.y = 0.0f;
        break;
    case InteractionId::PillBottle:
        scenes.scene2().pillBottleTransform.scale = glm::vec3(1.0f);
        break;
    case InteractionId::Flask:
        scenes.scene2().flaskLiquidEmissive = glm::vec3(0.0f);
        break;
    case InteractionId::FumeHood:
        scenes.scene2().fumeHoodSashTransform.position.y = 0.0f;
        break;
    }
}
