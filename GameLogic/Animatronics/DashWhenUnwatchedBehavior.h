#pragma once

#include "IAnimatronicBehavior.h"

class DashWhenUnwatchedBehavior : public IAnimatronicBehavior
{
public:
    DashWhenUnwatchedBehavior(ERoom targetDoor, double unwatchedSecondsBeforeDash)
        : targetDoor_(targetDoor)
        , unwatchedSecondsBeforeDash_(unwatchedSecondsBeforeDash)
    {
    }

    ERoom getTargetDoor() const override
    {
        return targetDoor_;
    }

    bool canMove(ERoom, std::optional<ECamera>, const BuildingMap&) const override
    {
        return false;
    }

    void update(double deltaSeconds, ERoom currentRoom, std::optional<ECamera> watchedCamera, const BuildingMap& map) override
    {
        if (map.isRoomWatched(currentRoom, watchedCamera))
        {
            unwatchedSeconds_ = 0.0;
        }
        else
        {
            unwatchedSeconds_ += deltaSeconds;
        }
    }

    bool isDashing() const override
    {
        return unwatchedSeconds_ >= unwatchedSecondsBeforeDash_;
    }

    void reset() override
    {
        unwatchedSeconds_ = 0.0;
    }

private:
    ERoom targetDoor_;
    double unwatchedSecondsBeforeDash_;
    double unwatchedSeconds_ = 0.0;
};