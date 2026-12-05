#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/Window.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <exception>
#include <iostream>

int main()
{
    try
    {
        Window window(1280, 720, "3D World Navigation");
        Input input(window.handle());
        FrameTimer timer;

        Shader texturedShader("shaders/textured.vert", "shaders/textured.frag");
        Model testCube("assets/models/test/cube.obj");
        Transform testCubeTransform;

        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 1.5f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            testCubeTransform.rotationDegrees.y += 45.0f * deltaTime;

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            testCube.draw(texturedShader, testCubeTransform);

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
