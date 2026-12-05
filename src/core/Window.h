#pragma once

#include <string>

struct GLFWwindow;

class Window
{
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    void swapBuffersAndPollEvents();

    GLFWwindow* handle() const { return glfwWindow; }
    int width() const;
    int height() const;
    float aspectRatio() const;

private:
    GLFWwindow* glfwWindow = nullptr;
};
