#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

class Scene1Room
{
public:
    Scene1Room();

    void draw(const Shader& shader) const;
    RoomBounds walkableBounds() const;

private:
    static constexpr float halfSize = 10.0f;
    static constexpr float wallClearance = 0.5f;

    Model room;
    Transform roomTransform;
};
