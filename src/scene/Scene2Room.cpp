#include "scene/Scene2Room.h"

Scene2Room::Scene2Room()
    : room("assets/models/scene2/room.obj")
{
}

void Scene2Room::draw(const Shader& shader) const
{
    room.draw(shader, roomTransform);
}

RoomBounds Scene2Room::walkableBounds() const
{
    float limit = halfSize - wallClearance;
    return { -limit, limit, -limit, limit };
}