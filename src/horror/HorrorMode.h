#pragma once

#include "core/Input.h"
#include "scene/SceneManager.h"

class HorrorMode
{
public:
    bool handleInput(const Input& input, SceneManager& scenes);
    void update(float deltaTime, float totalTime, SceneManager& scenes);
    void resetObjects(SceneManager& scenes);

    bool isEnabled() const { return enabled; }

private:
    bool enabled = false;
    float posterTimer = 0.0f;

    void swingProjector(float time, SceneManager& scenes);
    void wobbleTrashBin(float time, SceneManager& scenes);
    void shakeWhiteboard(float time, SceneManager& scenes);
    void rattleBookshelf(float time, SceneManager& scenes);
    void rattleMedicineCabinet(float time, SceneManager& scenes);
    void swaySkeleton(float time, SceneManager& scenes);
    void slideStool(float time, SceneManager& scenes);
    void dropPoster(float deltaTime, SceneManager& scenes);
};
