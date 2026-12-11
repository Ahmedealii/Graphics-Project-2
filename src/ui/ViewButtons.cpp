#include "ui/ViewButtons.h"
#include "core/Input.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_easy_font.h>

#include <algorithm>
#include <string>

static const float buttonWidth = 190.0f;
static const float buttonHeight = 44.0f;
static const float screenMargin = 20.0f;
static const float buttonGap = 12.0f;
static const float textScale = 2.0f;

static const glm::vec4 activeColor(0.75f, 0.12f, 0.12f, 0.9f);
static const glm::vec4 inactiveColor(0.12f, 0.12f, 0.15f, 0.75f);
static const glm::vec4 textColor(0.95f, 0.95f, 0.95f, 1.0f);

struct LabelButton
{
    ViewButton button;
    int key;
    const char* label;
};

static const LabelButton allButtons[] = {
    {ViewButton::Top, GLFW_KEY_F1, "F1  Top"},
    {ViewButton::Front, GLFW_KEY_F2, "F2  Front"},
    {ViewButton::Side, GLFW_KEY_F3, "F3  Side"},
    {ViewButton::Perspective, GLFW_KEY_F4, "F4  Perspective"},
};
static const int buttonCount = 4;

static const int helpKey = GLFW_KEY_F5;
static const char* helpButtonLabel = "F5  Keys";
static const float helpPadding = 16.0f;
static const float helpLineHeight = 26.0f;
static const float helpActionColumn = 170.0f;
static const float helpPanelWidth = 640.0f;

struct KeyBinding
{
    const char* keys;
    const char* action;
};

static const KeyBinding allKeyBindings[] = {
    {"W A S D", "Move"},
    {"Arrows / Mouse", "Turn and look around"},
    {"Left click", "Capture the mouse for looking"},
    {"Esc", "Release the mouse / back to normal view"},
    {"E", "Interact (close to and facing the object)"},
    {"1 / 2", "Switch to Scene 1 / Scene 2"},
    {"F1 / F2 / F3", "Top / Front / Side view"},
    {"F4", "Perspective: first / third person"},
    {"F5", "Show / hide this list"},
    {"H", "Horror mode on / off"},
    {"J / K / L", "Change directional / point / spot light"},
    {"M", "Mute sound"},
};
static const int keyBindingCount = 12;

static std::vector<glm::vec2> rectangle(float left, float top, float width, float height)
{
    glm::vec2 topLeft(left, top);
    glm::vec2 topRight(left + width, top);
    glm::vec2 bottomRight(left + width, top + height);
    glm::vec2 bottomLeft(left, top + height);
    return {topLeft, topRight, bottomRight, topLeft, bottomRight, bottomLeft};
}

static std::vector<glm::vec2> textTriangles(const char* label)
{
    struct EasyFontVertex
    {
        float x, y, z;
        unsigned char color[4];
    };

    EasyFontVertex quadVertices[1000];
    std::string text(label);
    int quadCount = stb_easy_font_print(0, 0, text.data(), nullptr, quadVertices, sizeof(quadVertices));

    std::vector<glm::vec2> triangles;
    for (int quad = 0; quad < quadCount; quad++)
    {
        const EasyFontVertex* corner = &quadVertices[quad * 4];
        int order[6] = {0, 1, 2, 0, 2, 3};
        for (int k = 0; k < 6; k++)
        {
            int index = order[k];
            triangles.push_back(glm::vec2(corner[index].x * textScale, corner[index].y * textScale));
        }
    }
    return triangles;
}

ViewButtons::ViewButtons()
    : shader("shaders/ui.vert", "shaders/ui.frag")
{
    glGenVertexArrays(1, &vertexArray);
    glGenBuffers(1, &vertexBuffer);
    glBindVertexArray(vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), nullptr);
    glBindVertexArray(0);
}

ViewButtons::~ViewButtons()
{
    glDeleteBuffers(1, &vertexBuffer);
    glDeleteVertexArrays(1, &vertexArray);
}

bool ViewButtons::pressedButton(const Input& input, ViewButton& pressed) const
{
    for (int i = 0; i < buttonCount; i++)
    {
        if (input.wasPressed(allButtons[i].key))
        {
            pressed = allButtons[i].button;
            return true;
        }
    }
    return false;
}

void ViewButtons::handleHelpInput(const Input& input)
{
    if (input.wasPressed(helpKey))
        helpVisible = !helpVisible;
}

void ViewButtons::draw(int screenWidth, int screenHeight) const
{
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader.use();
    shader.setMat4("projection", glm::ortho(0.0f, float(screenWidth), float(screenHeight), 0.0f));

    for (int index = 0; index < buttonCount; index++)
        drawButton(index, allButtons[index].label, allButtons[index].button == activeButton);
    drawButton(4, helpButtonLabel, helpVisible);
    if (helpVisible)
        drawHelpPanel();

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void ViewButtons::drawButton(int index, const char* label, bool isActive) const
{
    float left = screenMargin + index * (buttonWidth + buttonGap);
    float top = screenMargin;
    glm::vec4 color = inactiveColor;
    if (isActive)
        color = activeColor;
    drawTriangles(rectangle(left, top, buttonWidth, buttonHeight), color);

    std::vector<glm::vec2> text = textTriangles(label);
    glm::vec2 textMin(1e9f), textMax(-1e9f);
    for (const glm::vec2& point : text)
    {
        textMin = glm::min(textMin, point);
        textMax = glm::max(textMax, point);
    }

    glm::vec2 buttonCenter(left + buttonWidth / 2.0f, top + buttonHeight / 2.0f);
    glm::vec2 offset = buttonCenter - (textMin + textMax) / 2.0f;
    for (glm::vec2& point : text)
        point += offset;

    drawTriangles(text, textColor);
}

void ViewButtons::drawHelpPanel() const
{
    const int lineCount = keyBindingCount;
    float left = screenMargin;
    float top = screenMargin + buttonHeight + buttonGap;
    float height = helpPadding * 2.0f + lineCount * helpLineHeight;
    drawTriangles(rectangle(left, top, helpPanelWidth, height), inactiveColor);

    for (int line = 0; line < lineCount; line++)
    {
        float lineTop = top + helpPadding + line * helpLineHeight;
        drawText(allKeyBindings[line].keys, {left + helpPadding, lineTop});
        drawText(allKeyBindings[line].action, {left + helpPadding + helpActionColumn, lineTop});
    }
}

void ViewButtons::drawText(const char* text, const glm::vec2& topLeft) const
{
    std::vector<glm::vec2> triangles = textTriangles(text);
    for (glm::vec2& point : triangles)
        point += topLeft;
    drawTriangles(triangles, textColor);
}

void ViewButtons::drawTriangles(const std::vector<glm::vec2>& corners, const glm::vec4& color) const
{
    shader.setVec4("color", color);

    glBindVertexArray(vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, corners.size() * sizeof(glm::vec2), corners.data(), GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(corners.size()));
    glBindVertexArray(0);
}
