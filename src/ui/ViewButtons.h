#pragma once

#include "core/Shader.h"

#include <glm/glm.hpp>

#include <optional>
#include <vector>

class Input;

enum class ViewButton
{
    Top,
    Front,
    Side,
    Perspective
};

class ViewButtons
{
public:
    ViewButtons();
    ~ViewButtons();

    ViewButtons(const ViewButtons&) = delete;
    ViewButtons& operator=(const ViewButtons&) = delete;

    std::optional<ViewButton> pressedButton(const Input& input) const;
    void setActive(ViewButton button) { activeButton = button; }
    ViewButton active() const { return activeButton; }

    void draw(int screenWidth, int screenHeight) const;

private:
    Shader shader;
    unsigned int vertexArray = 0;
    unsigned int vertexBuffer = 0;
    ViewButton activeButton = ViewButton::Perspective;

    void drawButton(int index, const char* label, bool isActive) const;
    void drawTriangles(const std::vector<glm::vec2>& corners, const glm::vec4& color) const;
};
