#pragma once

#include "audio/Audio.h"
#include "core/Input.h"

#include <functional>
#include <vector>

class HorrorMode
{
public:
    using SystemToggleCallback = std::function<void(bool enabled)>;
    using ObjectUpdateCallback = std::function<void(float deltaTime, float totalTime)>;
    using ObjectResetCallback = std::function<void()>;

    void registerSystem(const SystemToggleCallback& onToggle);
    void registerObject(const ObjectUpdateCallback& onUpdate, const ObjectResetCallback& onReset = nullptr);

    void handleInput(const Input& input, Audio& audio);
    void toggle(Audio& audio);
    void update(float deltaTime, float totalTime);

    bool isEnabled() const { return enabled; }

private:
    struct RegisteredObject
    {
        ObjectUpdateCallback onUpdate;
        ObjectResetCallback onReset;
    };

    bool enabled = false;
    std::vector<SystemToggleCallback> systemCallbacks;
    std::vector<RegisteredObject> objectCallbacks;
};