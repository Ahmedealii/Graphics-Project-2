#include "scene/Scene2Room.h"
#include "core/Shader.h"

namespace
{
    const float playerRadius = 0.35f;
    const float counterHeight = 0.89f;
}

Scene2Room::Scene2Room()
    : room("assets/models/scene2/room.obj"),
      ceiling("assets/models/scene2/ceiling.obj"),
      flaskStand("assets/models/scene2/flask_stand.obj"),
      benchClutter("assets/models/scene2/bench_clutter.obj"),
      glassCabinet("assets/models/scene2/glass_cabinet.obj"),
      stool("assets/models/scene2/stool.obj"),
      skeletonStand("assets/models/scene2/skeleton_stand.obj"),
      skeleton("assets/models/scene2/skeleton.glb"),
      displayBase("assets/models/scene2/display_base.obj"),
      anatomyTorso("assets/models/scene2/anatomy_torso.glb"),
      centrifuge("assets/models/scene2/centrifuge.obj"),
      medicineCabinet("assets/models/scene2/medicine_cabinet.obj"),
      pillBottle("assets/models/scene2/pill_bottle.obj"),
      flaskLiquid("assets/models/scene2/flask_liquid.obj"),
      fumeHood("assets/models/scene2/fume_hood.obj"),
      fumeHoodSash("assets/models/scene2/fume_hood_sash.obj"),
      periodicPoster("assets/models/scene2/periodic_poster.obj")
{
    flaskStandTransform.position = {-3.15f, counterHeight, 1.4f};
    benchClutterTransform.position = {-3.5f, counterHeight, -1.2f};
    glassCabinetTransform.position = {-2.7f, 0.0f, 6.72f};
    glassCabinetTransform.rotationDegrees.y = 180.0f;
    stoolTransform.position = {2.45f, 0.0f, 0.6f};
    skeletonStandTransform.position = {-1.35f, 0.0f, 6.35f};
    skeletonStandTransform.rotationDegrees.y = 180.0f;
    skeletonTransform = skeletonStandTransform;
    skeletonTransform.position.y = 0.06f;
    displayBaseTransform.position = {3.1f, counterHeight, -2.6f};
    displayBaseTransform.rotationDegrees.y = -90.0f;
    anatomyTorsoTransform = displayBaseTransform;
    anatomyTorsoTransform.position.y += 0.03f;
    centrifugeTransform.position = {3.15f, counterHeight, 1.6f};
    medicineCabinetTransform.position = {1.8f, 1.45f, 6.82f};
    medicineCabinetTransform.rotationDegrees.y = 180.0f;
    pillBottleTransform.position = {-3.15f, counterHeight, -3.2f};
    fumeHoodTransform.position = {-3.5f, 0.0f, -5.65f};
    fumeHoodTransform.rotationDegrees.y = 90.0f;
    fumeHoodSashTransform = fumeHoodTransform;
    periodicPosterTransform.position = {2.65f, 2.25f, -7.0f};
}

void Scene2Room::draw(const Shader& shader, bool showCeiling) const
{
    drawPass(shader, showCeiling, RenderPass::Solid);
    beginGlassPass();
    drawPass(shader, showCeiling, RenderPass::Glass);
    endGlassPass();
}

void Scene2Room::drawPass(const Shader& shader, bool showCeiling, RenderPass pass) const
{
    room.draw(shader, roomTransform, pass);
    if (showCeiling)
        ceiling.draw(shader, roomTransform, pass);
    flaskStand.draw(shader, flaskStandTransform, pass);
    benchClutter.draw(shader, benchClutterTransform, pass);
    glassCabinet.draw(shader, glassCabinetTransform, pass);
    stool.draw(shader, stoolTransform, pass);
    skeletonStand.draw(shader, skeletonStandTransform, pass);
    skeleton.draw(shader, skeletonTransform, pass);
    displayBase.draw(shader, displayBaseTransform, pass);
    anatomyTorso.draw(shader, anatomyTorsoTransform, pass);
    centrifuge.draw(shader, centrifugeTransform, pass);
    medicineCabinet.draw(shader, medicineCabinetTransform, pass);
    pillBottle.draw(shader, pillBottleTransform, pass);
    fumeHood.draw(shader, fumeHoodTransform, pass);
    fumeHoodSash.draw(shader, fumeHoodSashTransform, pass);
    periodicPoster.draw(shader, periodicPosterTransform, pass);

    shader.setVec3("emissiveColor", flaskLiquidEmissive);
    flaskLiquid.draw(shader, flaskStandTransform, pass);
    shader.setVec3("emissiveColor", glm::vec3(0.0f));
}

std::vector<RoomBounds> Scene2Room::walkableAreas() const
{
    float aisle = 3.5f - 0.75f - playerRadius;
    float wall = 3.5f - playerRadius;
    RoomBounds centralAisle = {-aisle, aisle, -7.0f + playerRadius, 7.0f - playerRadius};
    float fumeHoodFront = -3.5f + 0.8f + playerRadius;
    RoomBounds frontArea = {fumeHoodFront, wall, -7.0f + playerRadius, -4.8f - playerRadius};
    return {centralAisle, frontArea};
}

std::vector<RoomBounds> Scene2Room::roomInteriors() const
{
    return {{-3.5f, 3.5f, -7.0f, 7.0f}};
}
