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
}

bool Input::isHeld(int key) const
{
    return heldNow[key];
}

bool Input::wasPressed(int key) const
{
    return heldNow[key] && !heldLastFrame[key];
}
