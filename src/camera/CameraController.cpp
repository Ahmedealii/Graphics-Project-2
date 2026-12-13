#include "camera/CameraController.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

static float smoothFactor(float elapsed, float duration)
{
    if (duration <= 0.0f)
        return 1.0f;
    float t = elapsed / duration;
    if (t < 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    return t * t * (3.0f - 2.0f * t);
}

static bool insideWithMargin(const std::vector<RoomBounds>& areas, const glm::vec3& point, float margin)
{
    for (int i = 0; i < (int)areas.size(); i++)
    {
        const RoomBounds& area = areas[i];
        bool insideX = point.x >= area.minX - margin && point.x <= area.maxX + margin;
        bool insideZ = point.z >= area.minZ - margin && point.z <= area.maxZ + margin;
        if (insideX && insideZ)
            return true;
    }
    return false;
}

static glm::vec3 pullCameraOutOfWalls(const glm::vec3& pivot, const glm::vec3& desired, const std::vector<RoomBounds>& areas)
{
    const int steps = 30;
    const float wallMargin = 0.2f;
    glm::vec3 lastFree = pivot;
    for (int step = 1; step <= steps; step++)
    {
        glm::vec3 point = glm::mix(pivot, desired, (float)step / steps);
        if (!insideWithMargin(areas, point, wallMargin))
            break;
        lastFree = point;
    }
    return lastFree;
}

bool CameraController::screenMoveForward(glm::vec3& direction) const
{
    switch (viewMode)
    {
    case ViewButton::Top:
        direction = glm::vec3(0.0f, 0.0f, -1.0f);
        return true;
    case ViewButton::Front:
        direction = glm::vec3(0.0f, 0.0f, 1.0f);
        return true;
    case ViewButton::Side:
        direction = glm::vec3(1.0f, 0.0f, 0.0f);
        return true;
    default:
        return false;
    }
}

void CameraController::handleViewButtonPress(ViewButton pressed, ViewButtons& uiButtons)
{
    if (pressed == ViewButton::Perspective)
    {
        if (viewMode == ViewButton::Perspective)
            thirdPerson = !thirdPerson;
        else
            viewMode = ViewButton::Perspective;
    }
    else
    {
        viewMode = pressed;
    }

    uiButtons.setActive(viewMode);
}

void CameraController::handleInput(const Input& input, ViewButtons& uiButtons)
{
    if (input.wasPressed(GLFW_KEY_ESCAPE) && viewMode != ViewButton::Perspective)
    {
        viewMode = ViewButton::Perspective;
        uiButtons.setActive(ViewButton::Perspective);
    }
}

void CameraController::update(float deltaTime)
{
    shakeTime += deltaTime;

    if (flyActive)
        flyElapsed += deltaTime;

    if (returning)
    {
        returnElapsed += deltaTime;
        if (returnElapsed >= 0.45f)
        {
            returning = false;
            returnElapsed = 0.0f;
        }
    }
}

void CameraController::flyTo(const glm::vec3& targetCameraPos, const glm::vec3& targetLookAt, float)
{
    flyActive = true;
    returning = false;
    flyElapsed = 0.0f;
    returnElapsed = 0.0f;
    flyTargetPos = targetCameraPos;
    flyLookTarget = targetLookAt;
}

void CameraController::returnFromFly()
{
    if (!flyActive)
        return;

    flyActive = false;
    returning = true;
    returnElapsed = 0.0f;
}

void CameraController::cancelFly()
{
    flyActive = false;
    returning = false;
    flyElapsed = 0.0f;
    returnElapsed = 0.0f;
}

void CameraController::setHorrorMode(bool enabled)
{
    horrorEnabled = enabled;
}

bool CameraController::isFirstPerson() const
{
    return viewMode == ViewButton::Perspective && !thirdPerson && !flyActive && !returning;
}

glm::vec4 CameraController::roomClipPlane(SceneId activeScene) const
{
    if (flyActive || returning)
        return glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    if (viewMode == ViewButton::Front)
    {
        if (activeScene == SceneId::Scene1)
            return glm::vec4(0.0f, 0.0f, 1.0f, 9.25f);
        return glm::vec4(0.0f, 0.0f, 1.0f, 6.95f);
    }

    if (viewMode == ViewButton::Side)
    {
        if (activeScene == SceneId::Scene1)
            return glm::vec4(1.0f, 0.0f, 0.0f, 4.95f);
        return glm::vec4(1.0f, 0.0f, 0.0f, 3.45f);
    }

    return glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
}

glm::mat4 CameraController::viewMatrix(const Player& player, SceneId activeScene, const std::vector<RoomBounds>& walkableAreas) const
{
    glm::vec3 camPos;
    glm::vec3 camTarget;
    glm::vec3 camUp;
    baseCameraFor(player, activeScene, walkableAreas, camPos, camTarget, camUp);

    if (flyActive)
    {
        float t = smoothFactor(flyElapsed, 0.55f);
        camPos = glm::mix(camPos, flyTargetPos, t);
        camTarget = glm::mix(camTarget, flyLookTarget, t);
        camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    }
    else if (returning)
    {
        float t = smoothFactor(returnElapsed, 0.45f);
        camPos = glm::mix(flyTargetPos, camPos, t);
        camTarget = glm::mix(flyLookTarget, camTarget, t);
        camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    }

    if (horrorEnabled)
    {
        glm::vec3 shake(
            0.035f * std::sin(shakeTime * 27.0f),
            0.030f * std::cos(shakeTime * 33.0f),
            0.025f * std::sin(shakeTime * 21.0f));
        camPos += shake;
        camTarget += shake * 0.5f;
    }

    return glm::lookAt(camPos, camTarget, camUp);
}

void CameraController::baseCameraFor(const Player& player, SceneId activeScene, const std::vector<RoomBounds>& walkableAreas, glm::vec3& outPos, glm::vec3& outTarget, glm::vec3& outUp) const
{
    if (viewMode == ViewButton::Top)
    {
        outUp = glm::vec3(0.0f, 0.0f, -1.0f);
        if (activeScene == SceneId::Scene1)
        {
            outPos = glm::vec3(0.0f, 19.5f, -3.5f);
            outTarget = glm::vec3(0.0f, 0.0f, -3.51f);
        }
        else
        {
            outPos = glm::vec3(0.0f, 16.0f, 0.0f);
            outTarget = glm::vec3(0.0f, 0.0f, -0.01f);
        }
        return;
    }

    if (viewMode == ViewButton::Front)
    {
        outUp = glm::vec3(0.0f, 1.0f, 0.0f);
        if (activeScene == SceneId::Scene1)
        {
            outPos = glm::vec3(0.0f, 3.2f, -15.5f);
            outTarget = glm::vec3(0.0f, 1.4f, -3.0f);
        }
        else
        {
            outPos = glm::vec3(0.0f, 2.5f, -11.5f);
            outTarget = glm::vec3(0.0f, 1.3f, 0.0f);
        }
        return;
    }

    if (viewMode == ViewButton::Side)
    {
        outUp = glm::vec3(0.0f, 1.0f, 0.0f);
        if (activeScene == SceneId::Scene1)
        {
            outPos = glm::vec3(-16.5f, 3.2f, -3.5f);
            outTarget = glm::vec3(0.0f, 1.4f, -3.5f);
        }
        else
        {
            outPos = glm::vec3(-11.0f, 2.5f, 0.0f);
            outTarget = glm::vec3(0.0f, 1.3f, 0.0f);
        }
        return;
    }

    outUp = glm::vec3(0.0f, 1.0f, 0.0f);
    if (!thirdPerson)
    {
        outPos = player.eyePosition();
        outTarget = outPos + player.lookDirection();
    }
    else
    {
        glm::vec3 forward = player.horizontalForward();
        glm::vec3 pivot = player.position() + glm::vec3(0.0f, 1.85f, 0.0f);
        outPos = pullCameraOutOfWalls(pivot, pivot - forward * 2.1f, walkableAreas);
        outTarget = player.position() + glm::vec3(0.0f, 1.35f, 0.0f) + forward * 1.4f
            + glm::vec3(0.0f, std::sin(glm::radians(player.pitch())) * 0.8f, 0.0f);
    }
}
