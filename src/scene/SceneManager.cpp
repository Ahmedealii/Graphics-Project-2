#include "scene/SceneManager.h"

#include <GLFW/glfw3.h>

bool SceneManager::handleInput(const Input& input, Audio& audio)
{
    if (input.wasPressed(GLFW_KEY_1))
        return switchTo(SceneId::Scene1, audio);
    if (input.wasPressed(GLFW_KEY_2))
        return switchTo(SceneId::Scene2, audio);
    return false;
}

bool SceneManager::switchTo(SceneId targetScene, Audio& audio)
{
    if (targetScene == currentScene)
        return false;

    currentScene = targetScene;
    audio.playSound("scene_switch.wav");
    return true;
}

void SceneManager::draw(const Shader& shader, bool showCeiling) const
{
    if (currentScene == SceneId::Scene1)
        scene1Room.draw(shader, showCeiling);
    else
        scene2Room.draw(shader, showCeiling);
}

std::vector<RoomBounds> SceneManager::walkableAreas() const
{
    if (currentScene == SceneId::Scene1)
        return scene1Room.walkableAreas();
    return scene2Room.walkableAreas();
}

std::vector<RoomBounds> SceneManager::roomInteriors() const
{
    if (currentScene == SceneId::Scene1)
        return scene1Room.roomInteriors();
    return scene2Room.roomInteriors();
}
