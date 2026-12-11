#include "audio/Audio.h"
#include "camera/CameraController.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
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
                audio.playMusic(enabled ? "horror_ambience.mp3" : "background_music.wav");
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

        InteractiveObjectConfig chairConfig;
        chairConfig.sceneId = 1;
        chairConfig.position = {1.35f, 0.6f, -4.42f};
        chairConfig.triggerDistance = 2.6f;
        chairConfig.viewingAngleDegrees = 45.0f;
        chairConfig.cameraPosition = {0.35f, 1.45f, -5.3f};
        chairConfig.animationType = InteractionAnimationType::Custom;
        chairConfig.animationDuration = 2.5f;
        chairConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float eased = progress * progress * (3.0f - 2.0f * progress);
            sceneManager.scene1().labChairTransform.rotationDegrees.y = 720.0f * eased;
        };
        chairConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene1().labChairTransform.rotationDegrees.y = 0.0f;
        };
        interactionManager.addObject(InteractiveObject(chairConfig));

        InteractiveObjectConfig examPapersConfig;
        examPapersConfig.sceneId = 1;
        examPapersConfig.position = {-1.88f, 0.8f, -3.9f};
        examPapersConfig.triggerDistance = 2.4f;
        examPapersConfig.viewingAngleDegrees = 45.0f;
        examPapersConfig.cameraPosition = {-1.88f, 1.45f, -2.85f};
        examPapersConfig.animationType = InteractionAnimationType::Custom;
        examPapersConfig.animationDuration = 2.5f;
        examPapersConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float pulse = std::sin(progress * 3.14159265f);
            sceneManager.scene1().examPapersTransform.scale = glm::vec3(1.0f + 0.4f * pulse, 1.0f + 9.0f * pulse, 1.0f + 0.4f * pulse);
        };
        examPapersConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene1().examPapersTransform.scale = glm::vec3(1.0f);
        };
        interactionManager.addObject(InteractiveObject(examPapersConfig));

        InteractiveObjectConfig flaskConfig;
        flaskConfig.sceneId = 2;
        flaskConfig.position = {-3.15f, 1.2f, 1.4f};
        flaskConfig.triggerDistance = 2.6f;
        flaskConfig.viewingAngleDegrees = 45.0f;
        flaskConfig.cameraPosition = {-2.45f, 1.4f, 1.4f};
        flaskConfig.animationType = InteractionAnimationType::Custom;
        flaskConfig.animationDuration = 3.0f;
        flaskConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float pulse = std::sin(progress * 3.14159265f);
            glm::vec3 green(0.1f, 0.9f, 0.25f);
            glm::vec3 purple(0.7f, 0.1f, 0.9f);
            glm::vec3 blue(0.1f, 0.35f, 1.0f);
            glm::vec3 color = progress < 0.5f ? glm::mix(green, purple, progress * 2.0f) : glm::mix(purple, blue, progress * 2.0f - 1.0f);
            sceneManager.scene2().flaskLiquidEmissive = color * pulse;
        };
        flaskConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene2().flaskLiquidEmissive = glm::vec3(0.0f);
        };
        interactionManager.addObject(InteractiveObject(flaskConfig));

        InteractiveObjectConfig fumeHoodConfig;
        fumeHoodConfig.sceneId = 2;
        fumeHoodConfig.position = {-2.77f, 1.35f, -5.65f};
        fumeHoodConfig.triggerDistance = 3.0f;
        fumeHoodConfig.viewingAngleDegrees = 50.0f;
        fumeHoodConfig.cameraPosition = {-1.0f, 1.6f, -5.65f};
        fumeHoodConfig.animationType = InteractionAnimationType::Custom;
        fumeHoodConfig.animationDuration = 2.5f;
        fumeHoodConfig.onCustomUpdate = [&sceneManager](float progress)
        {
            float pulse = std::sin(progress * 3.14159265f);
            sceneManager.scene2().fumeHoodSashTransform.position.y = 0.6f * pulse;
        };
        fumeHoodConfig.onCustomReset = [&sceneManager]()
        {
            sceneManager.scene2().fumeHoodSashTransform.position.y = 0.0f;
        };
        interactionManager.addObject(InteractiveObject(fumeHoodConfig));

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

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                Transform& board = sceneManager.scene1().whiteboardTransform;
                board.rotationDegrees.z = 5.0f * std::sin(totalTime * 1.1f) + 1.2f * std::sin(totalTime * 23.0f);
                board.position.y = 1.45f + 0.012f * std::sin(totalTime * 31.0f);
            },
            [&sceneManager]()
            {
                sceneManager.scene1().whiteboardTransform.rotationDegrees = glm::vec3(0.0f);
                sceneManager.scene1().whiteboardTransform.position.y = 1.45f;
            });

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                float strength = 0.5f + 0.5f * std::sin(totalTime * 0.9f);
                Transform& shelf = sceneManager.scene1().bookshelfTransform;
                shelf.rotationDegrees.z = 1.6f * strength * std::sin(totalTime * 29.0f);
                shelf.position.x = -4.5f + 0.012f * strength * std::sin(totalTime * 41.0f);
            },
            [&sceneManager]()
            {
                sceneManager.scene1().bookshelfTransform.rotationDegrees = glm::vec3(0.0f);
                sceneManager.scene1().bookshelfTransform.position.x = -4.5f;
            });

        horrorMode.registerObject(
            [&sceneManager](float, float totalTime)
            {
                Transform& stool = sceneManager.scene2().stoolTransform;
                stool.position.z = 0.6f + 0.55f * std::sin(totalTime * 0.6f);
                stool.rotationDegrees.y = 40.0f * std::sin(totalTime * 0.45f);
            },
            [&sceneManager]()
            {
                sceneManager.scene2().stoolTransform.position.z = 0.6f;
                sceneManager.scene2().stoolTransform.rotationDegrees.y = 0.0f;
            });

        float posterHorrorTime = 0.0f;
        horrorMode.registerObject(
            [&sceneManager, &posterHorrorTime](float deltaTime, float)
            {
                const float fallStart = 5.0f;
                const float fallTime = 0.5f;
                if (sceneManager.activeScene() == SceneId::Scene2)
                    posterHorrorTime += deltaTime;
                float phase = posterHorrorTime;
                Transform& poster = sceneManager.scene2().periodicPosterTransform;
                if (phase < fallStart)
                {
                    float growth = phase / fallStart;
                    poster.position.y = 2.25f;
                    poster.rotationDegrees.x = 0.0f;
                    poster.rotationDegrees.z = 22.0f * growth * std::sin(phase * 2.2f);
                }
                else
                {
                    float fall = std::min((phase - fallStart) / fallTime, 1.0f);
                    poster.position.y = 2.25f - 1.6f * fall * fall;
                    poster.rotationDegrees.x = -14.0f * fall;
                    poster.rotationDegrees.z = 6.0f * (1.0f - fall);
                }
            },
            [&sceneManager, &posterHorrorTime]()
            {
                posterHorrorTime = 0.0f;
                sceneManager.scene2().periodicPosterTransform.position.y = 2.25f;
                sceneManager.scene2().periodicPosterTransform.rotationDegrees = glm::vec3(0.0f);
            });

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
            if (auto pressed = viewButtons.pressedButton(input))
                camera.handleViewButtonPress(*pressed, viewButtons);
            viewButtons.handleHelpInput(input);
            camera.handleInput(input, viewButtons);
            input.setCursorCaptured(mouseLook && camera.currentViewMode() == ViewButton::Perspective);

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
                player.update(input, deltaTime, sceneManager.walkableAreas(), audio, camera.screenMoveForward());
                interactionManager.handleInput(
                    input,
                    static_cast<int>(sceneManager.activeScene()),
                    player.position(),
                    player.horizontalForward(),
                    sceneManager.roomInteriors(),
                    [&camera, &audio](const glm::vec3& camPos, const glm::vec3& targetPos, float duration)
                    {
                        audio.playSound("interaction.wav");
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

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 view = camera.viewMatrix(player, sceneManager.activeScene(), sceneManager.walkableAreas());
            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            glm::mat4 invView = glm::inverse(view);
            glm::vec3 cameraPos = glm::vec3(invView[3]);
            glm::vec3 cameraForward = glm::normalize(-glm::vec3(invView[2]));

            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            texturedShader.setVec4("clipPlane", camera.roomClipPlane(sceneManager.activeScene()));
            lighting.apply(texturedShader, sceneManager.activeScene(), cameraPos, cameraForward);
            sceneManager.draw(texturedShader, camera.currentViewMode() == ViewButton::Perspective || camera.isFlying());

            texturedShader.setVec4("clipPlane", glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
            bool cameraInsideHead = glm::distance(cameraPos, player.eyePosition()) < 0.6f;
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
