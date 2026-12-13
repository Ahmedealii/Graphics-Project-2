#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

#include <glm/glm.hpp>

#include <vector>

class Scene2Room
{
public:
    Scene2Room();

    void draw(const Shader& shader, bool showCeiling = true) const;
    std::vector<RoomBounds> walkableAreas() const;
    std::vector<RoomBounds> roomInteriors() const;

    Transform flaskStandTransform;
    Transform benchClutterTransform;
    Transform glassCabinetTransform;
    Transform stoolTransform;
    Transform skeletonStandTransform;
    Transform skeletonTransform;
    Transform displayBaseTransform;
    Transform anatomyTorsoTransform;
    Transform centrifugeTransform;
    Transform medicineCabinetTransform;
    Transform pillBottleTransform;
    glm::vec3 flaskLiquidEmissive{0.0f};
    Transform fumeHoodTransform;
    Transform fumeHoodSashTransform;
    Transform periodicPosterTransform;

private:
    Model room;
    Model ceiling;
    Model flaskStand;
    Model benchClutter;
    Model glassCabinet;
    Model stool;
    Model skeletonStand;
    Model skeleton;
    Model displayBase;
    Model anatomyTorso;
    Model centrifuge;
    Model medicineCabinet;
    Model pillBottle;
    Model flaskLiquid;
    Model fumeHood;
    Model fumeHoodSash;
    Model periodicPoster;
    Transform roomTransform;

    void drawPass(const Shader& shader, bool showCeiling, RenderPass pass) const;
};
