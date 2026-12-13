#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

#include <glm/glm.hpp>

#include <vector>

class Scene1Room
{
public:
    Scene1Room();

    void draw(const Shader& shader, bool showCeiling = true) const;
    std::vector<RoomBounds> walkableAreas() const;
    std::vector<RoomBounds> roomInteriors() const;

    Transform labChairTransform;
    Transform pcMonitorTransform;
    glm::vec3 pcMonitorEmissive{0.0f};
    Transform ceilingProjectorTransform;
    glm::vec3 ceilingProjectorEmissive{0.0f};
    Transform serverRackTransform;
    Transform serverRackDoorTransform;
    Transform trashBinTransform;
    Transform whiteboardTransform;
    Transform examPapersTransform;
    Transform bookshelfTransform;

private:
    Model room;
    Model ceiling;
    Model labFurniture;
    Model labChair;
    Model pcMonitor;
    Model ceilingProjector;
    Model serverRack;
    Model serverRackDoor;
    Model trashBin;
    Model whiteboard;
    Model examPapers;
    Model bookshelf;
    Transform roomTransform;
};
