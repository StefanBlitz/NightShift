#include "pch.h"
#include "Animatronic.h"

#include <algorithm>
#include <utility>

Animatronic::Animatronic(EAnimatronicType type, std::unique_ptr<IAnimatronicBehavior> behavior, const BuildingMap& map)
    : type_(type)
    , behavior_(std::move(behavior))
    , map_(map)
    , room_(map.getStartRoom())
{
}

EAnimatronicType Animatronic::getType() const
{
    return type_;
}

ERoom Animatronic::getRoom() const
{
    return room_;
}

bool Animatronic::isAtTargetDoor() const
{
    return room_ == behavior_->getTargetDoor();
}

bool Animatronic::canMove(std::optional<ECamera> watchedCamera) const
{
    return !isAtTargetDoor() && behavior_->canMove(room_, watchedCamera, map_);
}

std::vector<ERoom> Animatronic::getMoveOptions() const
{
    return map_.getNeighborsCloserTo(room_, behavior_->getTargetDoor());
}

bool Animatronic::moveTo(ERoom destination)
{
    const std::vector<ERoom> options = getMoveOptions();
    if (std::find(options.begin(), options.end(), destination) == options.end())
    {
        return false;
    }
    room_ = destination;
    return true;
}

void Animatronic::returnToStart()
{
    room_ = map_.getStartRoom();
    behavior_->reset();
}

void Animatronic::update(double deltaSeconds, std::optional<ECamera> watchedCamera)
{
    behavior_->update(deltaSeconds, room_, watchedCamera, map_);
}

bool Animatronic::isDashing() const
{
    return !isAtTargetDoor() && behavior_->isDashing();
}

void Animatronic::dashToTargetDoor()
{
    if (isDashing())
    {
        room_ = behavior_->getTargetDoor();
    }
}