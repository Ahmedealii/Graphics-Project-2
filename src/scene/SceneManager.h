#pragma once

#include "audio/Audio.h"
#include "core/Input.h"
#include "core/Shader.h"
#include "scene/RoomBounds.h"
#include "scene/Scene1Room.h"
#include "scene/Scene2Room.h"

#include <vector>

enum class SceneId
{
    Scene1 = 1,
    Scene2 = 2
};

class SceneManager
{
public:
    bool handleInput(const Input& input, Audio& audio);
    bool switchTo(SceneId targetScene, Audio& audio);

    void draw(const Shader& shader, bool showCeiling = true) const;
    std::vector<RoomBounds> walkableAreas() const;
    std::vector<RoomBounds> roomInteriors() const;
    SceneId activeScene() const { return currentScene; }

    Scene1Room& scene1() { return scene1Room; }
    Scene2Room& scene2() { return scene2Room; }
    const Scene1Room& scene1() const { return scene1Room; }
    const Scene2Room& scene2() const { return scene2Room; }

private:
    SceneId currentScene = SceneId::Scene1;
    Scene1Room scene1Room;
    Scene2Room scene2Room;
};