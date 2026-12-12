#include "player/Player.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

Player::Player()
    : torsoModel("assets/models/player/man_torso.glb"),
      leftLegModel("assets/models/player/man_left_leg.glb"),
      rightLegModel("assets/models/player/man_right_leg.glb"),
      leftArmModel("assets/models/player/man_left_arm.glb"),
      rightArmModel("assets/models/player/man_right_arm.glb")
{
    resetForScene(SceneId::Scene1);
}

void Player::resetForScene(SceneId scene)
{
    if (scene == SceneId::Scene1)
    {
        playerPos = glm::vec3(-7.3f, 0.0f, 0.0f);
        yawDegrees = 0.0f;
    }
    else
    {
        playerPos = glm::vec3(0.0f, 0.0f, -5.5f);
        yawDegrees = 90.0f;
    }
    pitchDegrees = 0.0f;
    walkPhase = 0.0f;
    walkBlend = 0.0f;
}

void Player::update(const Input& input, float deltaTime, const std::vector<RoomBounds>& walkableAreas, Audio& audio, bool useScreenDirection, glm::vec3 screenForward)
{
    const float turnSpeed = 130.0f;
    const float pitchSpeed = 80.0f;
    const float mouseSensitivity = 0.12f;
    const float maxPitch = 60.0f;
    const float moveSpeed = 3.2f;

    if (input.isHeld(GLFW_KEY_LEFT))
        yawDegrees -= turnSpeed * deltaTime;
    if (input.isHeld(GLFW_KEY_RIGHT))
        yawDegrees += turnSpeed * deltaTime;
    if (input.isHeld(GLFW_KEY_UP))
        pitchDegrees += pitchSpeed * deltaTime;
    if (input.isHeld(GLFW_KEY_DOWN))
        pitchDegrees -= pitchSpeed * deltaTime;

    yawDegrees += input.mouseDeltaX() * mouseSensitivity;
    pitchDegrees -= input.mouseDeltaY() * mouseSensitivity;
    if (pitchDegrees > maxPitch)
        pitchDegrees = maxPitch;
    if (pitchDegrees < -maxPitch)
        pitchDegrees = -maxPitch;
    yawDegrees = wrapAngle(yawDegrees);

    float forwardInput = 0.0f;
    float rightInput = 0.0f;
    if (input.isHeld(GLFW_KEY_W))
        forwardInput += 1.0f;
    if (input.isHeld(GLFW_KEY_S))
        forwardInput -= 1.0f;
    if (input.isHeld(GLFW_KEY_D))
        rightInput += 1.0f;
    if (input.isHeld(GLFW_KEY_A))
        rightInput -= 1.0f;

    stepSoundTimer -= deltaTime;
    if (stepSoundTimer < 0.0f)
        stepSoundTimer = 0.0f;
    bumpSoundTimer -= deltaTime;
    if (bumpSoundTimer < 0.0f)
        bumpSoundTimer = 0.0f;

    bool moved = false;
    bool blocked = false;

    if (forwardInput != 0.0f || rightInput != 0.0f)
    {
        glm::vec3 moveDir = horizontalForward() * forwardInput + rightVector() * rightInput;
        if (useScreenDirection)
        {
            glm::vec3 screenRight = glm::cross(screenForward, glm::vec3(0.0f, 1.0f, 0.0f));
            moveDir = screenForward * forwardInput + screenRight * rightInput;
        }
        float length = glm::length(moveDir);
        if (length > 0.0001f)
            moveDir /= length;

        if (useScreenDirection)
            turnBodyToward(moveDir, deltaTime);

        glm::vec3 delta = moveDir * moveSpeed * deltaTime;

        if (std::abs(delta.x) > 0.00001f)
        {
            if (isInsideAny(walkableAreas, playerPos.x + delta.x, playerPos.z))
            {
                playerPos.x += delta.x;
                moved = true;
            }
            else
            {
                blocked = true;
            }
        }

        if (std::abs(delta.z) > 0.00001f)
        {
            if (isInsideAny(walkableAreas, playerPos.x, playerPos.z + delta.z))
            {
                playerPos.z += delta.z;
                moved = true;
            }
            else
            {
                blocked = true;
            }
        }
    }

    if (moved)
    {
        walkPhase += deltaTime * 9.5f;
        walkBlend = std::min(1.0f, walkBlend + deltaTime * 8.0f);
    }
    else
    {
        walkBlend = std::max(0.0f, walkBlend - deltaTime * 8.0f);
        if (walkBlend == 0.0f)
            walkPhase = 0.0f;
    }

    if (moved && stepSoundTimer <= 0.0f)
    {
        audio.playSound("footsteps.mp3");
        stepSoundTimer = 0.36f;
    }

    if (blocked && bumpSoundTimer <= 0.0f)
    {
        audio.playSound("boundary_bump.mp3");
        bumpSoundTimer = 0.45f;
    }
}

void Player::draw(const Shader& shader) const
{
    float bob = std::abs(std::sin(walkPhase)) * 0.03f * walkBlend;

    Transform torsoTransform;
    torsoTransform.position = playerPos + glm::vec3(0.0f, bob, 0.0f);
    torsoTransform.rotationDegrees.y = -yawDegrees + 90.0f;
    torsoTransform.scale = glm::vec3(0.01f);
    torsoModel.draw(shader, torsoTransform, RenderPass::Solid);

    float swing = std::sin(walkPhase) * 30.0f * walkBlend;
    drawLimb(shader, leftLegModel, -0.09f, 0.82f + bob, -swing);
    drawLimb(shader, rightLegModel, 0.09f, 0.82f + bob, swing);
    drawLimb(shader, leftArmModel, -0.21f, 1.40f + bob, swing * 0.85f);
    drawLimb(shader, rightArmModel, 0.21f, 1.40f + bob, -swing * 0.85f);
}

void Player::drawLimb(const Shader& shader, const Model& limb, float pivotX, float pivotY, float swingDegrees) const
{
    Transform transform;
    transform.position = playerPos + glm::vec3(0.0f, pivotY, 0.0f) - rightVector() * pivotX;
    transform.rotationDegrees.y = -yawDegrees + 90.0f;
    transform.rotationDegrees.x = swingDegrees;
    transform.scale = glm::vec3(0.01f);
    limb.draw(shader, transform, RenderPass::Solid);
}

void Player::turnBodyToward(const glm::vec3& direction, float deltaTime)
{
    const float bodyTurnSpeed = 540.0f;
    float targetYaw = glm::degrees(std::atan2(direction.z, direction.x));
    float difference = wrapAngle(targetYaw - yawDegrees);
    float maxStep = bodyTurnSpeed * deltaTime;
    if (difference > maxStep)
        difference = maxStep;
    if (difference < -maxStep)
        difference = -maxStep;
    yawDegrees += difference;
}

float Player::wrapAngle(float degrees) const
{
    while (degrees > 180.0f)
        degrees -= 360.0f;
    while (degrees < -180.0f)
        degrees += 360.0f;
    return degrees;
}

glm::vec3 Player::horizontalForward() const
{
    float yawRad = glm::radians(yawDegrees);
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}

glm::vec3 Player::rightVector() const
{
    float yawRad = glm::radians(yawDegrees);
    return glm::normalize(glm::vec3(-std::sin(yawRad), 0.0f, std::cos(yawRad)));
}

glm::vec3 Player::lookDirection() const
{
    float yawRad = glm::radians(yawDegrees);
    float pitchRad = glm::radians(pitchDegrees);
    float cosPitch = std::cos(pitchRad);
    return glm::normalize(glm::vec3(
        cosPitch * std::cos(yawRad),
        std::sin(pitchRad),
        cosPitch * std::sin(yawRad)));
}