#include "scene/Scene1Room.h"
#include "core/Shader.h"

namespace
{
    const float playerRadius = 0.35f;

    RoomBounds shrink(RoomBounds area)
    {
        return {area.minX + playerRadius, area.maxX - playerRadius, area.minZ + playerRadius, area.maxZ - playerRadius};
    }
}

Scene1Room::Scene1Room()
    : room("assets/models/scene1/room.obj"),
      ceiling("assets/models/scene1/ceiling.obj"),
      labFurniture("assets/models/scene1/lab_furniture.obj"),
      labChair("assets/models/scene1/lab_chair.obj"),
      pcMonitor("assets/models/scene1/pc_monitor.obj"),
      ceilingProjector("assets/models/scene1/ceiling_projector.obj"),
      serverRack("assets/models/scene1/server_rack.obj"),
      serverRackDoor("assets/models/scene1/server_rack_door.obj"),
      trashBin("assets/models/scene1/trash_bin.obj")
{
    labChairTransform.position = {1.35f, 0.0f, -4.42f};
    pcMonitorTransform.position = {-1.35f, 0.74f, -3.63f};
    ceilingProjectorTransform.position = {0.0f, 2.8f, -5.2f};
    serverRackTransform.position = {-4.60f, 0.0f, -2.25f};
    serverRackDoorTransform.position = {-4.60f, 0.0f, -2.25f};
    trashBinTransform.position = {-3.2f, 0.0f, -1.0f};
}

void Scene1Room::draw(const Shader& shader, bool showCeiling) const
{
    shader.setVec3("emissiveColor", glm::vec3(0.0f));
    room.draw(shader, roomTransform, RenderPass::Solid);
    if (showCeiling)
    {
        ceiling.draw(shader, roomTransform, RenderPass::Solid);
        shader.setVec3("emissiveColor", ceilingProjectorEmissive);
        ceilingProjector.draw(shader, ceilingProjectorTransform, RenderPass::Solid);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
    }
    labFurniture.draw(shader, roomTransform, RenderPass::Solid);
    labChair.draw(shader, labChairTransform, RenderPass::Solid);
    serverRack.draw(shader, serverRackTransform, RenderPass::Solid);
    serverRackDoor.draw(shader, serverRackDoorTransform, RenderPass::Solid);
    trashBin.draw(shader, trashBinTransform, RenderPass::Solid);

    shader.setVec3("emissiveColor", pcMonitorEmissive);
    pcMonitor.draw(shader, pcMonitorTransform, RenderPass::Solid);
    shader.setVec3("emissiveColor", glm::vec3(0.0f));

    beginGlassPass();
    room.draw(shader, roomTransform, RenderPass::Glass);
    endGlassPass();
}

std::vector<RoomBounds> Scene1Room::walkableAreas() const
{
    RoomBounds hallway = shrink({-10.0f, 12.0f, -1.3f, 1.3f});
    RoomBounds doorway = {-0.6f + playerRadius, 0.6f - playerRadius, -1.4f - playerRadius - 0.1f, -1.3f + playerRadius + 0.1f};
    RoomBounds labFront = shrink({-5.0f, 5.0f, -3.45f, -1.4f});
    RoomBounds labAisle = shrink({-0.75f, 0.75f, -9.3f, -1.4f});
    RoomBounds backRowGap = shrink({-5.0f, 5.0f, -7.65f, -6.84f});
    RoomBounds middleRowGap = shrink({-5.0f, 5.0f, -5.55f, -4.74f});
    return {hallway, doorway, labFront, labAisle, backRowGap, middleRowGap};
}
