#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

#include <vector>

class Scene1Room
{
public:
    Scene1Room();

    void draw(const Shader& shader, bool showCeiling = true) const;
    std::vector<RoomBounds> walkableAreas() const;

    Transform labChairTransform;

private:
    Model room;
    Model ceiling;
    Model labFurniture;
    Model labChair;
    Transform roomTransform;
};
