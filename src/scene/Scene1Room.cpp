#include "scene/Scene1Room.h"

Scene1Room::Scene1Room()
    : room("assets/models/scene1/room.obj")
{
}

void Scene1Room::draw(const Shader& shader) const
{
    room.draw(shader, roomTransform);
}

RoomBounds Scene1Room::walkableBounds() const
{
    float limit = halfSize - wallClearance;
    return {-limit, limit, -limit, limit};
}
