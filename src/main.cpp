#include "audio/Audio.h"
#include "core/FrameTimer.h"
#include "core/Input.h"
#include "core/Model.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/Window.h"
#include "horror/HorrorMode.h"
#include "interaction/InteractionManager.h"
#include "lighting/Lighting.h"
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

        horrorMode.registerSystem([&lighting, &audio](bool enabled)
        {
            lighting.setHorrorMode(enabled);
            if (enabled)
                audio.playSound("horror_ambience.wav");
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
                sceneManager.scene2().medicineCabinetTransform.rotationDegrees.y = 180.0f + 4.5f * std::sin(totalTime * 28.0f);
                sceneManager.scene2().medicineCabinetTransform.position.x = 1.8f + 0.015f * std::cos(totalTime * 35.0f);
            },
            [&sceneManager]()
            {
                sceneManager.scene2().medicineCabinetTransform.rotationDegrees.y = 180.0f;
                sceneManager.scene2().medicineCabinetTransform.position.x = 1.8f;
            });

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
            lighting.handleInput(input, audio);

            horrorMode.update(deltaTime, timer.totalTime());
            lighting.update(deltaTime);
            interactionManager.update(deltaTime, nullptr);

            glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 view = sceneManager.activeScene() == SceneId::Scene1 ? scene1View : scene2View;
            glm::mat4 projection = glm::perspective(glm::radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
            texturedShader.use();
            texturedShader.setMat4("view", view);
            texturedShader.setMat4("projection", projection);
            lighting.apply(texturedShader, sceneManager.activeScene());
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