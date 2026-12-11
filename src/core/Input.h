#pragma once

#include <array>

struct GLFWwindow;

class Input
{
public:
    explicit Input(GLFWwindow* window);

    void update();
    bool isHeld(int key) const;
    bool wasPressed(int key) const;

    void setCursorCaptured(bool captured);
    bool wasLeftClicked() const { return leftHeldNow && !leftHeldLastFrame; }
    float mouseDeltaX() const { return mouseDx; }
    float mouseDeltaY() const { return mouseDy; }

private:
    static constexpr int keyCount = 349;

    GLFWwindow* window;
    std::array<bool, keyCount> heldNow{};
    std::array<bool, keyCount> heldLastFrame{};

    bool leftHeldNow = false;
    bool leftHeldLastFrame = false;
    bool cursorCaptured = false;
    bool hasLastCursor = false;
    double lastCursorX = 0.0;
    double lastCursorY = 0.0;
    float mouseDx = 0.0f;
    float mouseDy = 0.0f;
};
