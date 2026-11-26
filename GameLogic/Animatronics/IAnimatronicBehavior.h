#pragma once

#include <optional>

#include "../API/AnimatronicEnums.h"
#include "BuildingMap.h"

class IAnimatronicBehavior
{
public:
    virtual ~IAnimatronicBehavior() = default;

    virtual ERoom getTargetDoor() const = 0;
    virtual bool canMove(ERoom currentRoom, std::optional<ECamera> watchedCamera, const BuildingMap& map) const = 0;

    virtual void update(double, ERoom, std::optional<ECamera>, const BuildingMap&)
    {
    }

    virtual bool isDashing() const
    {
        return false;
    }

    virtual void reset()
    {
    }
};