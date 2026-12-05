#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Window.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <exception>
#include <iostream>

int main()
{
    try
    {
        Window window(1280, 720, "3D World Navigation");
        Input input(window.handle());
        FrameTimer timer;

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            window.swapBuffersAndPollEvents();
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << "\n";
        return 1;
    }
    return 0;
}
