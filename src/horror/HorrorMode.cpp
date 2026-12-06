#include "horror/HorrorMode.h"

#include <GLFW/glfw3.h>

void HorrorMode::registerSystem(const SystemToggleCallback& onToggle)
{
    if (onToggle)
        systemCallbacks.push_back(onToggle);
}

void HorrorMode::registerObject(const ObjectUpdateCallback& onUpdate, const ObjectResetCallback& onReset)
{
    if (onUpdate)
        objectCallbacks.push_back({ onUpdate, onReset });
}

void HorrorMode::handleInput(const Input& input, Audio& audio)
{
    if (input.wasPressed(GLFW_KEY_H))
        toggle(audio);
}

void HorrorMode::toggle(Audio& audio)
{
    enabled = !enabled;
    audio.playSound("horror_toggle.wav");

    for (const auto& callback : systemCallbacks)
        callback(enabled);

    if (!enabled)
    {
        for (const auto& entry : objectCallbacks)
        {
            if (entry.onReset)
                entry.onReset();
        }
    }
}

void HorrorMode::update(float deltaTime, float totalTime)
{
    if (!enabled)
        return;

    for (const auto& entry : objectCallbacks)
        entry.onUpdate(deltaTime, totalTime);
}