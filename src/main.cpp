#include "audio/Audio.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/Window.h"
#include "horror/HorrorMode.h"
#include "interaction/InteractionManager.h"
#include "scene/SceneManager.h"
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
        SceneManager sceneManager;
        HorrorMode horrorMode;
        InteractionManager interactionManager;

        glm::mat4 scene1View = glm::lookAt(glm::vec3(-7.3f, 1.6f, 0.0f), glm::vec3(0.0f, 1.4f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 scene2View = glm::lookAt(glm::vec3(0.0f, 1.6f, -5.5f), glm::vec3(0.0f, 1.3f, 2.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        audio.playMusic("background_music.mp3");

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            if (input.wasPressed(GLFW_KEY_M))
                audio.toggleMute();
            if (auto pressed = viewButtons.pressedButton(input))
                viewButtons.setActive(*pressed);
            if (sceneManager.handleInput(input, audio))
                interactionManager.resetAll();

            horrorMode.handleInput(input, audio);
            horrorMode.update(deltaTime, timer.totalTime());
            interactionManager.update(deltaTime, nullptr);

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 view = sceneManager.activeScene() == SceneId::Scene1 ? scene1View : scene2View;
            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            sceneManager.draw(texturedShader, viewButtons.active() != ViewButton::Top);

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