#pragma once

#include "IAnimatronicBehavior.h"

class DoorChaserBehavior : public IAnimatronicBehavior
{
public:
    explicit DoorChaserBehavior(ERoom targetDoor)
        : targetDoor_(targetDoor)
    {
    }

    ERoom getTargetDoor() const override
    {
        return targetDoor_;
    }

    bool canMove(ERoom, std::optional<ECamera>, const BuildingMap&) const override
    {
        return true;
    }

private:
    ERoom targetDoor_;
};