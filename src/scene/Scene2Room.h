#pragma once

#include "core/Model.h"
#include "core/Transform.h"
#include "scene/RoomBounds.h"

#include <vector>

class Scene2Room
{
public:
    Scene2Room();

    void draw(const Shader& shader, bool showCeiling = true) const;
    std::vector<RoomBounds> walkableAreas() const;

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
    Transform roomTransform;

    void drawPass(const Shader& shader, bool showCeiling, RenderPass pass) const;
};
