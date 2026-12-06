#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

class Scene2Room
{
public:
    Scene2Room();

    void draw(const Shader& shader) const;
    RoomBounds walkableBounds() const;

private:
    static constexpr float halfSize = 10.0f;
    static constexpr float wallClearance = 0.5f;

    Model room;
    Transform roomTransform;
};
