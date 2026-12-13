#pragma once

struct GLFWwindow;

class Input
{
public:
    Input(GLFWwindow* window);

    void update();
    bool isHeld(int key) const;
    bool wasPressed(int key) const;

    void setCursorCaptured(bool captured);
    bool wasLeftClicked() const { return leftHeldNow && !leftHeldLastFrame; }
    float mouseDeltaX() const { return mouseDx; }
    float mouseDeltaY() const { return mouseDy; }

private:
    static const int keyCount = 349;

    GLFWwindow* window;
    bool heldNow[keyCount];
    bool heldLastFrame[keyCount];

    bool leftHeldNow = false;
    bool leftHeldLastFrame = false;
    bool cursorCaptured = false;
    bool hasLastCursor = false;
    double lastCursorX = 0.0;
    double lastCursorY = 0.0;
    float mouseDx = 0.0f;
    float mouseDy = 0.0f;
};
