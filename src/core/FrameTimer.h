#pragma once

class FrameTimer
{
public:
    FrameTimer();
    float nextDeltaTime();
    float totalTime() const { return lastFrameTime; }

private:
    float lastFrameTime = 0.0f;
};
