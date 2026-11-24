#pragma once
#pragma once

#include <optional>
#include <unordered_map>
#include <vector>

#include "../API/AnimatronicEnums.h"

class BuildingMap
{
public:
    BuildingMap();

    ERoom getStartRoom() const;
    const std::vector<ERoom>& getNeighbors(ERoom room) const;
    std::optional<ECamera> getCamera(ERoom room) const;
    std::optional<int> getDistance(ERoom from, ERoom to) const;

private:
    std::unordered_map<ERoom, std::vector<ERoom>> neighbors_;
    std::unordered_map<ERoom, ECamera> cameras_;
};