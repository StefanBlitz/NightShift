#pragma once

#include "IAnimatronicBehavior.h"

class FrozenWhenWatchedBehavior : public IAnimatronicBehavior
{
public:
    explicit FrozenWhenWatchedBehavior(ERoom targetDoor)
        : targetDoor_(targetDoor)
    {
    }

    ERoom getTargetDoor() const override
    {
        return targetDoor_;
    }

    bool canMove(ERoom currentRoom, std::optional<ECamera> watchedCamera, const BuildingMap& map) const override
    {
        return !map.isRoomWatched(currentRoom, watchedCamera);
    }

private:
    ERoom targetDoor_;
};