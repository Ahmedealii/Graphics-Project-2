#include "core/Window.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdexcept>

static void resizeViewport(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}

Window::Window(int width, int height, const std::string& title)
{
    if (!glfwInit())
        throw std::runtime_error("Failed to initialise GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    glfwWindow = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!glfwWindow)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create an OpenGL 3.3 core window");
    }

    glfwMakeContextCurrent(glfwWindow);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        throw std::runtime_error("Failed to load OpenGL functions with GLAD");

    glfwSetFramebufferSizeCallback(glfwWindow, resizeViewport);
    glViewport(0, 0, this->width(), this->height());
    glEnable(GL_DEPTH_TEST);
}

Window::~Window()
{
    glfwDestroyWindow(glfwWindow);
    glfwTerminate();
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(glfwWindow);
}

void Window::swapBuffersAndPollEvents()
{
    glfwSwapBuffers(glfwWindow);
    glfwPollEvents();
}

int Window::width() const
{
    int width, height;
    glfwGetFramebufferSize(glfwWindow, &width, &height);
    return width;
}

int Window::height() const
{
    int width, height;
    glfwGetFramebufferSize(glfwWindow, &width, &height);
    return height;
}

float Window::aspectRatio() const
{
    int h = height();
    if (h <= 0)
        return 1.0f;
    return (float)width() / h;
}
