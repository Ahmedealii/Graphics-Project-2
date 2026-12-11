#include "horror/HorrorMode.h"

#include <GLFW/glfw3.h>

#include <cmath>

bool HorrorMode::handleInput(const Input& input, SceneManager& scenes)
{
    if (!input.wasPressed(GLFW_KEY_H))
        return false;

    enabled = !enabled;
    if (!enabled)
        resetObjects(scenes);
    return true;
}

void HorrorMode::update(float deltaTime, float totalTime, SceneManager& scenes)
{
    if (!enabled)
        return;

    swingProjector(totalTime, scenes);
    wobbleTrashBin(totalTime, scenes);
    shakeWhiteboard(totalTime, scenes);
    rattleBookshelf(totalTime, scenes);
    rattleMedicineCabinet(totalTime, scenes);
    swaySkeleton(totalTime, scenes);
    slideStool(totalTime, scenes);
    dropPoster(deltaTime, scenes);
}

void HorrorMode::resetObjects(SceneManager& scenes)
{
    Scene1Room& lab = scenes.scene1();
    lab.ceilingProjectorTransform.rotationDegrees = glm::vec3(0.0f);
    lab.ceilingProjectorEmissive = glm::vec3(0.0f);
    lab.trashBinTransform.rotationDegrees = glm::vec3(0.0f);
    lab.whiteboardTransform.rotationDegrees = glm::vec3(0.0f);
    lab.whiteboardTransform.position.y = 1.45f;
    lab.bookshelfTransform.rotationDegrees = glm::vec3(0.0f);
    lab.bookshelfTransform.position.x = -4.5f;

    Scene2Room& pharmacy = scenes.scene2();
    pharmacy.medicineCabinetTransform.rotationDegrees.y = 180.0f;
    pharmacy.medicineCabinetTransform.position.x = 1.8f;
    pharmacy.skeletonTransform.rotationDegrees = glm::vec3(0.0f, 180.0f, 0.0f);
    pharmacy.stoolTransform.position.z = 0.6f;
    pharmacy.stoolTransform.rotationDegrees.y = 0.0f;
    pharmacy.periodicPosterTransform.position.y = 2.25f;
    pharmacy.periodicPosterTransform.rotationDegrees = glm::vec3(0.0f);
    posterTimer = 0.0f;
}

void HorrorMode::swingProjector(float time, SceneManager& scenes)
{
    Scene1Room& lab = scenes.scene1();
    lab.ceilingProjectorTransform.rotationDegrees.z = 8.0f * std::sin(time * 2.2f);
    lab.ceilingProjectorTransform.rotationDegrees.x = 4.0f * std::cos(time * 1.7f);
    float glow = 0.6f + 0.4f * std::sin(time * 6.0f);
    lab.ceilingProjectorEmissive = glm::vec3(0.25f, 0.55f, 0.35f) * glow;
}

void HorrorMode::wobbleTrashBin(float time, SceneManager& scenes)
{
    Transform& bin = scenes.scene1().trashBinTransform;
    bin.rotationDegrees.z = 12.0f * std::sin(time * 3.8f);
    bin.rotationDegrees.x = 8.0f * std::cos(time * 2.9f);
}

void HorrorMode::shakeWhiteboard(float time, SceneManager& scenes)
{
    Transform& board = scenes.scene1().whiteboardTransform;
    board.rotationDegrees.z = 5.0f * std::sin(time * 1.1f) + 1.2f * std::sin(time * 23.0f);
    board.position.y = 1.45f + 0.012f * std::sin(time * 31.0f);
}

void HorrorMode::rattleBookshelf(float time, SceneManager& scenes)
{
    float strength = 0.5f + 0.5f * std::sin(time * 0.9f);
    Transform& shelf = scenes.scene1().bookshelfTransform;
    shelf.rotationDegrees.z = 1.6f * strength * std::sin(time * 29.0f);
    shelf.position.x = -4.5f + 0.012f * strength * std::sin(time * 41.0f);
}

void HorrorMode::rattleMedicineCabinet(float time, SceneManager& scenes)
{
    Transform& cabinet = scenes.scene2().medicineCabinetTransform;
    cabinet.rotationDegrees.y = 180.0f + 4.5f * std::sin(time * 28.0f);
    cabinet.position.x = 1.8f + 0.015f * std::cos(time * 35.0f);
}

void HorrorMode::swaySkeleton(float time, SceneManager& scenes)
{
    Transform& skeleton = scenes.scene2().skeletonTransform;
    skeleton.rotationDegrees.z = 6.0f * std::sin(time * 2.6f);
    skeleton.rotationDegrees.y = 180.0f + 25.0f * std::sin(time * 1.9f);
}

void HorrorMode::slideStool(float time, SceneManager& scenes)
{
    Transform& stool = scenes.scene2().stoolTransform;
    stool.position.z = 0.6f + 0.55f * std::sin(time * 0.6f);
    stool.rotationDegrees.y = 40.0f * std::sin(time * 0.45f);
}

void HorrorMode::dropPoster(float deltaTime, SceneManager& scenes)
{
    const float swingTime = 5.0f;
    const float fallTime = 0.5f;

    if (scenes.activeScene() == SceneId::Scene2)
        posterTimer += deltaTime;

    Transform& poster = scenes.scene2().periodicPosterTransform;
    if (posterTimer < swingTime)
    {
        float growth = posterTimer / swingTime;
        poster.position.y = 2.25f;
        poster.rotationDegrees.x = 0.0f;
        poster.rotationDegrees.z = 22.0f * growth * std::sin(posterTimer * 2.2f);
    }
    else
    {
        float fall = (posterTimer - swingTime) / fallTime;
        if (fall > 1.0f)
            fall = 1.0f;
        poster.position.y = 2.25f - 1.6f * fall * fall;
        poster.rotationDegrees.x = -14.0f * fall;
        poster.rotationDegrees.z = 6.0f * (1.0f - fall);
    }
}
