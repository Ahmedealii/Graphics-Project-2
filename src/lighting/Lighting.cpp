#include "lighting/Lighting.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>

void Lighting::handleInput(const Input& input, Audio& audio)
{
    if (input.wasPressed(GLFW_KEY_J))
    {
        dirMode = (dirMode + 1) % 4;
        audio.playSound("light_key.wav");
    }
    if (input.wasPressed(GLFW_KEY_K))
    {
        pointMode = (pointMode + 1) % 5;
        audio.playSound("light_key.wav");
    }
    if (input.wasPressed(GLFW_KEY_L))
    {
        spotMode = (spotMode + 1) % 4;
        audio.playSound("light_key.wav");
    }
}

void Lighting::update(float deltaTime)
{
    animationTime += deltaTime;
}

void Lighting::setHorrorMode(bool enabled)
{
    horrorEnabled = enabled;
}

void Lighting::apply(const Shader& shader, SceneId activeScene, const glm::vec3& cameraPos, const glm::vec3& cameraForward) const
{
    applyDirectionalLight(shader);
    applyPointLight(shader, activeScene);
    applySpotLight(shader, cameraPos, cameraForward);
}

void Lighting::applyDirectionalLight(const Shader& shader) const
{
    glm::vec3 direction = glm::normalize(glm::vec3(-0.35f, -1.0f, -0.25f));
    glm::vec3 ambient(0.18f, 0.20f, 0.25f);
    glm::vec3 diffuse(0.38f, 0.42f, 0.50f);
    glm::vec3 specular(0.35f, 0.38f, 0.45f);
    float intensity = 1.0f;

    if (horrorEnabled)
    {
        ambient = glm::vec3(0.05f, 0.06f, 0.09f);
        diffuse = glm::vec3(0.10f, 0.12f, 0.18f);
        specular = glm::vec3(0.15f, 0.18f, 0.25f);
        intensity = 0.7f;
    }
    else if (dirMode == 1)
    {
        ambient = glm::vec3(0.26f, 0.28f, 0.32f);
        diffuse = glm::vec3(0.58f, 0.60f, 0.66f);
        specular = glm::vec3(0.50f, 0.50f, 0.55f);
        intensity = 1.2f;
    }
    else if (dirMode == 2)
    {
        ambient = glm::vec3(0.22f, 0.17f, 0.13f);
        diffuse = glm::vec3(0.48f, 0.36f, 0.26f);
        specular = glm::vec3(0.45f, 0.35f, 0.25f);
        intensity = 1.0f;
    }
    else if (dirMode == 3)
    {
        ambient = glm::vec3(0.06f, 0.07f, 0.10f);
        diffuse = glm::vec3(0.12f, 0.14f, 0.18f);
        specular = glm::vec3(0.10f, 0.10f, 0.15f);
        intensity = 0.8f;
    }

    shader.setVec3("dirLight.direction", direction);
    shader.setVec3("dirLight.ambient", ambient);
    shader.setVec3("dirLight.diffuse", diffuse);
    shader.setVec3("dirLight.specular", specular);
    shader.setFloat("dirLight.intensity", intensity);
}

void Lighting::applyPointLight(const Shader& shader, SceneId activeScene) const
{
    glm::vec3 position = activeScene == SceneId::Scene1
        ? glm::vec3(-1.5f, 2.5f, -0.8f)
        : glm::vec3(0.0f, 2.7f, 0.5f);

    glm::vec3 color(1.0f, 0.95f, 0.85f);
    float intensity = 1.15f;

    if (horrorEnabled)
    {
        color = glm::vec3(0.75f, 0.88f, 0.45f);
        intensity = 1.1f * horrorFlicker();
    }
    else
    {
        float pulse = 1.0f + 0.08f * std::sin(animationTime * 3.0f);
        if (pointMode == 1)
        {
            color = glm::vec3(0.90f, 0.96f, 1.0f);
            intensity = 1.6f * pulse;
        }
        else if (pointMode == 2)
        {
            color = glm::vec3(1.0f, 0.72f, 0.38f);
            intensity = 1.25f * pulse;
        }
        else if (pointMode == 3)
        {
            intensity = 0.0f;
        }
        else if (pointMode == 4)
        {
            float blend = 0.5f + 0.5f * std::sin(animationTime * 9.0f);
            color = glm::mix(glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 0.92f, 0.62f), blend);
            intensity = 1.5f * horrorFlicker();
        }
        else
        {
            intensity = 1.15f * pulse;
        }
    }

    shader.setVec3("pointLight.position", position);
    shader.setVec3("pointLight.ambient", color * 0.08f);
    shader.setVec3("pointLight.diffuse", color);
    shader.setVec3("pointLight.specular", color);
    shader.setFloat("pointLight.constant", 1.0f);
    shader.setFloat("pointLight.linear", 0.09f);
    shader.setFloat("pointLight.quadratic", 0.032f);
    shader.setFloat("pointLight.intensity", intensity);
}

void Lighting::applySpotLight(const Shader& shader, const glm::vec3& cameraPos, const glm::vec3& cameraForward) const
{
    glm::vec3 position = cameraPos + glm::vec3(0.0f, -0.08f, 0.0f);
    glm::vec3 direction = glm::length(cameraForward) > 0.0001f
        ? glm::normalize(cameraForward)
        : glm::vec3(1.0f, 0.0f, 0.0f);

    glm::vec3 color(1.0f, 0.98f, 0.92f);
    float intensity = 1.6f;

    if (horrorEnabled)
    {
        color = glm::vec3(1.0f, 0.18f, 0.15f);
        intensity = 2.1f * (0.75f + 0.25f * horrorFlicker());
    }
    else if (spotMode == 1)
    {
        color = glm::vec3(0.55f, 0.90f, 1.0f);
        intensity = 1.8f;
    }
    else if (spotMode == 2)
    {
        color = glm::vec3(1.0f, 0.82f, 0.45f);
        intensity = 1.7f;
    }
    else if (spotMode == 3)
    {
        intensity = 0.0f;
    }

    shader.setVec3("spotLight.position", position);
    shader.setVec3("spotLight.direction", direction);
    shader.setVec3("spotLight.ambient", color * 0.05f);
    shader.setVec3("spotLight.diffuse", color);
    shader.setVec3("spotLight.specular", color);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(14.0f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(22.0f)));
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.07f);
    shader.setFloat("spotLight.quadratic", 0.017f);
    shader.setFloat("spotLight.intensity", intensity);
}

float Lighting::horrorFlicker() const
{
    if (std::sin(animationTime * 5.1f) > 0.82f)
        return 0.08f;

    float wave = std::sin(animationTime * 17.0f) * std::cos(animationTime * 7.3f);
    return 0.35f + 0.65f * (0.5f + 0.5f * wave);
}