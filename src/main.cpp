#include "audio/Audio.h"
#include "camera/CameraController.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Shader.h"
#include "core/Window.h"
#include "horror/HorrorMode.h"
#include "interaction/InteractionManager.h"
#include "lighting/Lighting.h"
#include "player/Player.h"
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
        Lighting lighting;
        Player player;
        CameraController camera;

        audio.playMusic("background_music.wav");
        bool mouseLook = true;

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            if (input.wasPressed(GLFW_KEY_M))
                audio.toggleMute();
            if (input.wasPressed(GLFW_KEY_ESCAPE) && camera.currentViewMode() == ViewButton::Perspective)
                mouseLook = false;
            if (input.wasLeftClicked())
                mouseLook = true;

            ViewButton pressedButton;
            if (viewButtons.pressedButton(input, pressedButton))
                camera.handleViewButtonPress(pressedButton, viewButtons);
            viewButtons.handleHelpInput(input);
            camera.handleInput(input, viewButtons);
            input.setCursorCaptured(mouseLook && camera.currentViewMode() == ViewButton::Perspective);

            if (sceneManager.handleInput(input, audio))
            {
                interactionManager.resetAll(sceneManager);
                player.resetForScene(sceneManager.activeScene());
                camera.cancelFly();
            }

            if (horrorMode.handleInput(input, sceneManager))
            {
                bool horrorOn = horrorMode.isEnabled();
                audio.playSound("horror_toggle.wav");
                lighting.setHorrorMode(horrorOn);
                camera.setHorrorMode(horrorOn);
                if (horrorOn)
                    audio.playMusic("horror_ambience.mp3");
                else
                    audio.playMusic("background_music.wav");
            }

            lighting.handleInput(input, audio);

            if (!camera.isFlying())
            {
                glm::vec3 screenForward;
                bool useScreenDirection = camera.screenMoveForward(screenForward);
                player.update(input, deltaTime, sceneManager.walkableAreas(), audio, useScreenDirection, screenForward);

                InteractiveObject* triggered = interactionManager.tryTrigger(
                    input,
                    (int)sceneManager.activeScene(),
                    player.position(),
                    player.horizontalForward(),
                    sceneManager.roomInteriors());
                if (triggered != nullptr)
                {
                    audio.playSound("interaction.wav");
                    camera.flyTo(triggered->cameraPosition(), triggered->position(), triggered->animationDuration());
                }
            }

            horrorMode.update(deltaTime, timer.totalTime(), sceneManager);
            lighting.update(deltaTime);
            camera.update(deltaTime);
            if (interactionManager.update(deltaTime, sceneManager))
                camera.returnFromFly();

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 view = camera.viewMatrix(player, sceneManager.activeScene(), sceneManager.walkableAreas());
            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            glm::mat4 inverseView = glm::inverse(view);
            glm::vec3 cameraPosition = glm::vec3(inverseView[3]);
            glm::vec3 cameraForward = glm::normalize(-glm::vec3(inverseView[2]));

            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            texturedShader.setVec4("clipPlane", camera.roomClipPlane(sceneManager.activeScene()));
            lighting.apply(texturedShader, sceneManager.activeScene(), cameraPosition, cameraForward);

            bool showCeiling = camera.currentViewMode() == ViewButton::Perspective || camera.isFlying();
            sceneManager.draw(texturedShader, showCeiling);

            texturedShader.setVec4("clipPlane", glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
            bool cameraInsideHead = glm::distance(cameraPosition, player.eyePosition()) < 0.6f;
            if (!camera.isFirstPerson() && !cameraInsideHead)
                player.draw(texturedShader);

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
