#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "../API/AnimatronicEnums.h"
#include "BuildingMap.h"
#include "IAnimatronicBehavior.h"

class Animatronic
{
public:
    Animatronic(EAnimatronicType type, std::unique_ptr<IAnimatronicBehavior> behavior, const BuildingMap& map);

    EAnimatronicType getType() const;
    ERoom getRoom() const;
    bool isAtTargetDoor() const;
    bool canMove(std::optional<ECamera> watchedCamera) const;
    std::vector<ERoom> getMoveOptions() const;
    bool moveTo(ERoom destination);
    void returnToStart();
    void update(double deltaSeconds, std::optional<ECamera> watchedCamera);
    bool isDashing() const;
    void dashToTargetDoor();

private:
    EAnimatronicType type_;
    std::unique_ptr<IAnimatronicBehavior> behavior_;
    const BuildingMap& map_;
    ERoom room_;
};