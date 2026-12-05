#include "core/FrameTimer.h"

#include <GLFW/glfw3.h>

#include <algorithm>

FrameTimer::FrameTimer()
    : lastFrameTime(static_cast<float>(glfwGetTime()))
{
}

float FrameTimer::nextDeltaTime()
{
    const float maxDeltaTime = 0.1f;
    float now = static_cast<float>(glfwGetTime());
    float deltaTime = now - lastFrameTime;
    lastFrameTime = now;
    return std::min(deltaTime, maxDeltaTime);
}
