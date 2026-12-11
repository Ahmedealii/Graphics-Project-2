#include "core/Input.h"

#include <GLFW/glfw3.h>

Input::Input(GLFWwindow* inputWindow)
{
    window = inputWindow;
    for (int key = 0; key < keyCount; key++)
    {
        heldNow[key] = false;
        heldLastFrame[key] = false;
    }
}

void Input::update()
{
    for (int key = 0; key < keyCount; key++)
        heldLastFrame[key] = heldNow[key];
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; key++)
        heldNow[key] = glfwGetKey(window, key) == GLFW_PRESS;

    leftHeldLastFrame = leftHeldNow;
    leftHeldNow = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    double x = 0.0;
    double y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    bool focused = glfwGetWindowAttrib(window, GLFW_FOCUSED) == GLFW_TRUE;
    bool tracking = cursorCaptured && hasLastCursor && focused;
    mouseDx = 0.0f;
    mouseDy = 0.0f;
    if (tracking)
    {
        mouseDx = (float)(x - lastCursorX);
        mouseDy = (float)(y - lastCursorY);
    }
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
    if (captured)
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        if (glfwRawMouseMotionSupported())
            glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }
    else
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        if (glfwRawMouseMotionSupported())
            glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
    }
}
