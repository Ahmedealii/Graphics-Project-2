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

private:
    static constexpr int keyCount = 349;

    GLFWwindow* window;
    std::array<bool, keyCount> heldNow{};
    std::array<bool, keyCount> heldLastFrame{};
};
