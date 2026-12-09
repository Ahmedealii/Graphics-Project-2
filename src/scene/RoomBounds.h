#pragma once

#include <vector>

struct RoomBounds
{
    float minX;
    float maxX;
    float minZ;
    float maxZ;

    bool contains(float x, float z) const
    {
        return x >= minX && x <= maxX && z >= minZ && z <= maxZ;
    }
};

inline bool isInsideAny(const std::vector<RoomBounds>& areas, float x, float z)
{
    for (const RoomBounds& area : areas)
        if (area.contains(x, z))
            return true;
    return false;
}
