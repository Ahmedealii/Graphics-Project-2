#include "core/Input.h"

#include <GLFW/glfw3.h>

static_assert(GLFW_KEY_LAST < 349, "Input::keyCount is too small for this GLFW version");

Input::Input(GLFWwindow* window)
    : window(window)
{
}

void Input::update()
{
    heldLastFrame = heldNow;
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key)
        heldNow[key] = glfwGetKey(window, key) == GLFW_PRESS;

    leftHeldLastFrame = leftHeldNow;
    leftHeldNow = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    double x = 0.0;
    double y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    bool focused = glfwGetWindowAttrib(window, GLFW_FOCUSED) == GLFW_TRUE;
    bool tracking = cursorCaptured && hasLastCursor && focused;
    mouseDx = tracking ? float(x - lastCursorX) : 0.0f;
    mouseDy = tracking ? float(y - lastCursorY) : 0.0f;
    lastCursorX = x;
    lastCursorY = y;
    hasLastCursor = focused;
}

bool Input::isHeld(int key) const
{
    return heldNow[key];
}

bool Input::wasPressed(int key) const
{
    return heldNow[key] && !heldLastFrame[key];
}

void Input::setCursorCaptured(bool captured)
{
    if (captured == cursorCaptured)
        return;

    cursorCaptured = captured;
    hasLastCursor = false;
    glfwSetInputMode(window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    if (glfwRawMouseMotionSupported())
        glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, captured ? GLFW_TRUE : GLFW_FALSE);
}
