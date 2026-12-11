#include "audio/Audio.h"
#include "camera/CameraController.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/Window.h"
<<<<<<< Updated upstream
#include "scene/Scene1Room.h"
=======
#include "horror/HorrorMode.h"
#include "interaction/InteractionManager.h"
#include "lighting/Lighting.h"
#include "player/Player.h"
#include "scene/SceneManager.h"
>>>>>>> Stashed changes
#include "ui/ViewButtons.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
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
<<<<<<< Updated upstream
        Scene1Room scene1Room;

        glm::mat4 view = glm::lookAt(glm::vec3(-7.3f, 1.6f, 0.0f), glm::vec3(0.0f, 1.4f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
=======
        SceneManager sceneManager;
        HorrorMode horrorMode;
        InteractionManager interactionManager;
        Lighting lighting;
        Player player;
        CameraController camera;

        horrorMode.registerSystem([&lighting, &camera, &audio](bool enabled)
            {
                lighting.setHorrorMode(enabled);
                camera.setHorrorMode(enabled);
                audio.playMusic(enabled ? "horror_ambience.mp3" : "background_music.mp3");
            });

        InteractiveObjectConfig monitorConfig;
        monitorConfig.sceneId = 1;
        monitorConfig.position = {-1.35f, 0.95f, -3.63f};
        monitorConfig.triggerDistance = 3.0f;
        monitorConfig.viewingAngleDegrees = 45.0f;
        monitorConfig.cameraPosition = {-1.35f, 1.25f, -4.55f};
        monitorConfig.animationType = InteractionAnimationType::Custom;
        monitorConfig.animationDuration = 2.5f;
        monitorConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float pulse = std::sin(progress * 3.14159265f);
            sceneManager.scene1().pcMonitorEmissive = glm::vec3(0.25f, 0.75f, 1.0f) * pulse;
        };
        monitorConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene1().pcMonitorEmissive = glm::vec3(0.0f);
        };
        interactionManager.addObject(InteractiveObject(monitorConfig));

        InteractiveObjectConfig serverRackConfig;
        serverRackConfig.sceneId = 1;
        serverRackConfig.position = {-4.22f, 0.95f, -2.25f};
        serverRackConfig.triggerDistance = 3.2f;
        serverRackConfig.viewingAngleDegrees = 50.0f;
        serverRackConfig.cameraPosition = {-2.5f, 1.3f, -2.25f};
        serverRackConfig.animationType = InteractionAnimationType::Custom;
        serverRackConfig.animationDuration = 2.5f;
        serverRackConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float slide = std::sin(progress * 3.14159265f);
            sceneManager.scene1().serverRackDoorTransform.position.z = -2.25f + 0.70f * slide;
        };
        serverRackConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene1().serverRackDoorTransform.position.z = -2.25f;
        };
        interactionManager.addObject(InteractiveObject(serverRackConfig));

        InteractiveObjectConfig centrifugeConfig;
        centrifugeConfig.sceneId = 2;
        centrifugeConfig.position = {3.15f, 1.02f, 1.6f};
        centrifugeConfig.triggerDistance = 3.0f;
        centrifugeConfig.viewingAngleDegrees = 45.0f;
        centrifugeConfig.cameraPosition = {2.1f, 1.45f, 1.6f};
        centrifugeConfig.animationType = InteractionAnimationType::Custom;
        centrifugeConfig.animationDuration = 2.5f;
        centrifugeConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            sceneManager.scene2().centrifugeTransform.rotationDegrees.y = progress * 1080.0f;
        };
        centrifugeConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene2().centrifugeTransform.rotationDegrees.y = 0.0f;
        };
        interactionManager.addObject(InteractiveObject(centrifugeConfig));

        InteractiveObjectConfig pillBottleConfig;
        pillBottleConfig.sceneId = 2;
        pillBottleConfig.position = {-3.15f, 1.0f, -3.2f};
        pillBottleConfig.triggerDistance = 3.2f;
        pillBottleConfig.viewingAngleDegrees = 50.0f;
        pillBottleConfig.cameraPosition = {-1.9f, 1.35f, -3.2f};
        pillBottleConfig.animationType = InteractionAnimationType::Custom;
        pillBottleConfig.animationDuration = 2.5f;
        pillBottleConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float pulse = std::sin(progress * 3.14159265f);
            sceneManager.scene2().pillBottleTransform.scale = glm::vec3(1.0f + 2.5f * pulse);
        };
        pillBottleConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene2().pillBottleTransform.scale = glm::vec3(1.0f);
        };
        interactionManager.addObject(InteractiveObject(pillBottleConfig));

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                sceneManager.scene1().ceilingProjectorTransform.rotationDegrees.z = 8.0f * std::sin(totalTime * 2.2f);
                sceneManager.scene1().ceilingProjectorTransform.rotationDegrees.x = 4.0f * std::cos(totalTime * 1.7f);
                float glow = 0.6f + 0.4f * std::sin(totalTime * 6.0f);
                sceneManager.scene1().ceilingProjectorEmissive = glm::vec3(0.25f, 0.55f, 0.35f) * glow;
            },
            [&sceneManager]()
            {
                sceneManager.scene1().ceilingProjectorTransform.rotationDegrees = glm::vec3(0.0f);
                sceneManager.scene1().ceilingProjectorEmissive = glm::vec3(0.0f);
            });

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                sceneManager.scene1().trashBinTransform.rotationDegrees.z = 12.0f * std::sin(totalTime * 3.8f);
                sceneManager.scene1().trashBinTransform.rotationDegrees.x = 8.0f * std::cos(totalTime * 2.9f);
            },
            [&sceneManager]()
            {
                sceneManager.scene1().trashBinTransform.rotationDegrees = glm::vec3(0.0f);
            });

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                sceneManager.scene2().medicineCabinetTransform.rotationDegrees.y = 180.0f + 4.5f * std::sin(totalTime * 28.0f);
                sceneManager.scene2().medicineCabinetTransform.position.x = 1.8f + 0.015f * std::cos(totalTime * 35.0f);
            },
            [&sceneManager]()
            {
                sceneManager.scene2().medicineCabinetTransform.rotationDegrees.y = 180.0f;
                sceneManager.scene2().medicineCabinetTransform.position.x = 1.8f;
            });

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                sceneManager.scene2().skeletonTransform.rotationDegrees.z = 6.0f * std::sin(totalTime * 2.6f);
                sceneManager.scene2().skeletonTransform.rotationDegrees.y = 180.0f + 25.0f * std::sin(totalTime * 1.9f);
            },
            [&sceneManager]()
            {
                sceneManager.scene2().skeletonTransform.rotationDegrees = glm::vec3(0.0f, 180.0f, 0.0f);
            });
>>>>>>> Stashed changes

        audio.playMusic("background_music.mp3");

        while (!window.shouldClose())
        {
            float deltaTime = timer.nextDeltaTime();
            input.update();

            if (input.wasPressed(GLFW_KEY_M))
                audio.toggleMute();
            if (auto pressed = viewButtons.pressedButton(input))
<<<<<<< Updated upstream
                viewButtons.setActive(*pressed);
=======
                camera.handleViewButtonPress(*pressed, viewButtons);
            camera.handleInput(input, viewButtons);

            if (sceneManager.handleInput(input, audio))
            {
                interactionManager.resetAll();
                player.resetForScene(sceneManager.activeScene());
                camera.cancelFly();
            }

            horrorMode.handleInput(input, audio);
            lighting.handleInput(input, audio);

            if (!camera.isFlying())
            {
                player.update(input, deltaTime, sceneManager.walkableAreas(), audio, camera.currentViewMode() == ViewButton::Top);
                interactionManager.handleInput(
                    input,
                    static_cast<int>(sceneManager.activeScene()),
                    player.position(),
                    player.horizontalForward(),
                    [&camera](const glm::vec3& camPos, const glm::vec3& targetPos, float duration)
                    {
                        camera.flyTo(camPos, targetPos, duration);
                    });
            }

            horrorMode.update(deltaTime, timer.totalTime());
            lighting.update(deltaTime);
            camera.update(deltaTime);
            interactionManager.update(deltaTime, [&camera]()
            {
                camera.returnFromFly();
            });
>>>>>>> Stashed changes

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

<<<<<<< Updated upstream
=======
            glm::mat4 view = camera.viewMatrix(player, sceneManager.activeScene());
>>>>>>> Stashed changes
            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            glm::mat4 invView = glm::inverse(view);
            glm::vec3 cameraPos = glm::vec3(invView[3]);
            glm::vec3 cameraForward = glm::normalize(-glm::vec3(invView[2]));

            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
<<<<<<< Updated upstream
            scene1Room.draw(texturedShader);
=======
            texturedShader.setVec4("clipPlane", camera.roomClipPlane(sceneManager.activeScene()));
            lighting.apply(texturedShader, sceneManager.activeScene(), cameraPos, cameraForward);
            sceneManager.draw(texturedShader, viewButtons.active() != ViewButton::Top);
>>>>>>> Stashed changes

            texturedShader.setVec4("clipPlane", glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
            if (!camera.isFirstPerson())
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
