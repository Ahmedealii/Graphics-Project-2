#include "audio/Audio.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/Window.h"
#include "scene/Scene1Room.h"
#include "ui/ViewButtons.h"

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
        Audio audio;
        ViewButtons viewButtons;

        Shader texturedShader("shaders/textured.vert", "shaders/textured.frag");
        Scene1Room scene1Room;
        Model testCube("assets/models/test/cube.obj");
        Transform testCubeTransform;
        testCubeTransform.position = {0.0f, 0.5f, 0.0f};

        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 3.0f, 9.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        audio.playMusic("background_music.mp3");

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            if (input.wasPressed(GLFW_KEY_M))
                audio.toggleMute();
            if (auto pressed = viewButtons.pressedButton(input))
                viewButtons.setActive(*pressed);

            testCubeTransform.rotationDegrees.y += 45.0f * deltaTime;

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            scene1Room.draw(texturedShader);
            testCube.draw(texturedShader, testCubeTransform);

            viewButtons.draw(window.width(), window.height());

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
