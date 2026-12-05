#include "pch.h"
#include "AnimatronicSystem.h"

#include <cstddef>
#include <algorithm>

#include "AnimatronicConfig.h"
#include "DashWhenUnwatchedBehavior.h"
#include "DoorChaserBehavior.h"
#include "FrozenWhenWatchedBehavior.h"

namespace
{
    bool isDoorClosedAt(ERoom doorRoom, const OfficeSnapshot& office)
    {
        const EDoorState doorState = doorRoom == ERoom::LeftDoor ? office.leftDoor : office.rightDoor;
        return doorState == EDoorState::Closed;
    }

    void announceMove(const Animatronic& animatronic, ERoom from, IAnimatronicMoveListener& listener)
    {
        listener.onAnimatronicMoved(animatronic.getType(), from, animatronic.getRoom());
    }
}

AnimatronicSystem::AnimatronicSystem(std::shared_ptr<IRandomGenerator> randomGenerator)
    : randomGenerator_(std::move(randomGenerator))
{
    slots_.reserve(4);
    addAnimatronic(EAnimatronicType::Frank, std::make_unique<FrozenWhenWatchedBehavior>(ERoom::RightDoor));
    addAnimatronic(EAnimatronicType::Bart, std::make_unique<DoorChaserBehavior>(ERoom::LeftDoor));
    addAnimatronic(EAnimatronicType::Chiki, std::make_unique<DoorChaserBehavior>(ERoom::RightDoor));
    addAnimatronic(EAnimatronicType::Ferret,
        std::make_unique<DashWhenUnwatchedBehavior>(
            ERoom::LeftDoor, AnimatronicConfig::ferretUnwatchedSecondsBeforeDash));
}

void AnimatronicSystem::startNight()
{
    for (AnimatronicSlot& slot : slots_)
    {
        slot.animatronic.returnToStart();
        slot.secondsSinceMoveAttempt = 0.0;
        slot.secondsAtDoor = 0.0;
    }
    powerOutSeconds_ = 0.0;
    powerOutAttackDelaySeconds_.reset();
}

std::optional<EAnimatronicType> AnimatronicSystem::update(double deltaSeconds, const OfficeSnapshot& office,
    IAnimatronicMoveListener& listener)
{
    if (const std::optional<EAnimatronicType> finalAttacker = updatePowerOutAttack(deltaSeconds, office))
    {
        return finalAttacker;
    }

    for (AnimatronicSlot& slot : slots_)
    {
        if (const std::optional<EAnimatronicType> attacker = updateAnimatronic(slot, deltaSeconds, office, listener))
        {
            return attacker;
        }
    }
    return std::nullopt;
}

std::vector<EAnimatronicType> AnimatronicSystem::getAnimatronicsIn(ERoom room) const
{
    std::vector<EAnimatronicType> animatronicsInRoom;
    for (const AnimatronicSlot& slot : slots_)
    {
        if (slot.animatronic.getRoom() == room)
        {
            animatronicsInRoom.push_back(slot.animatronic.getType());
        }
    }
    return animatronicsInRoom;
}

std::vector<EAnimatronicType> AnimatronicSystem::getAnimatronicsOn(ECamera camera) const
{
    std::vector<EAnimatronicType> animatronicsOnCamera;
    for (const AnimatronicSlot& slot : slots_)
    {
        if (map_.getCamera(slot.animatronic.getRoom()) == camera)
        {
            animatronicsOnCamera.push_back(slot.animatronic.getType());
        }
    }
    return animatronicsOnCamera;
}

void AnimatronicSystem::addAnimatronic(EAnimatronicType type, std::unique_ptr<IAnimatronicBehavior> behavior)
{
    slots_.emplace_back(Animatronic(type, std::move(behavior), map_));
}

std::optional<EAnimatronicType> AnimatronicSystem::updatePowerOutAttack(double deltaSeconds,
    const OfficeSnapshot& office)
{
    if (!office.isPowerOut)
    {
        return std::nullopt;
    }

    if (!powerOutAttackDelaySeconds_.has_value())
    {
        powerOutAttackDelaySeconds_ = randomGenerator_->nextInt(AnimatronicConfig::minPowerOutAttackDelaySeconds,
            AnimatronicConfig::maxPowerOutAttackDelaySeconds);
    }

    powerOutSeconds_ += deltaSeconds;
    if (powerOutSeconds_ >= *powerOutAttackDelaySeconds_)
    {
        return EAnimatronicType::Frank;
    }
    return std::nullopt;
}

std::optional<EAnimatronicType> AnimatronicSystem::updateAnimatronic(AnimatronicSlot& slot, double deltaSeconds,
    const OfficeSnapshot& office,
    IAnimatronicMoveListener& listener)
{
    Animatronic& animatronic = slot.animatronic;
    animatronic.update(deltaSeconds, office.watchedCamera);

    if (animatronic.isAtTargetDoor())
    {
        return updateAtDoor(slot, deltaSeconds, office, listener);
    }

    if (animatronic.isDashing())
    {
        dashToDoor(slot, listener);
        return std::nullopt;
    }

    slot.secondsSinceMoveAttempt += deltaSeconds;
    if (slot.secondsSinceMoveAttempt < AnimatronicConfig::moveIntervalSeconds)
    {
        return std::nullopt;
    }
    slot.secondsSinceMoveAttempt = 0.0;

    if (animatronic.canMove(office.watchedCamera) && rollSucceeds(office.aggressivenessPercent))
    {
        moveTowardDoor(animatronic, listener);
    }
    return std::nullopt;
}

std::optional<EAnimatronicType> AnimatronicSystem::updateAtDoor(AnimatronicSlot& slot, double deltaSeconds,
    const OfficeSnapshot& office,
    IAnimatronicMoveListener& listener)
{
    if (isDoorClosedAt(slot.animatronic.getRoom(), office))
    {
        sendBackToStart(slot, listener);
        return std::nullopt;
    }

    slot.secondsAtDoor += deltaSeconds;
    if (slot.secondsAtDoor >= AnimatronicConfig::attackDelaySeconds)
    {
        return slot.animatronic.getType();
    }
    return std::nullopt;
}

void AnimatronicSystem::dashToDoor(AnimatronicSlot& slot, IAnimatronicMoveListener& listener)
{
    const ERoom from = slot.animatronic.getRoom();
    slot.animatronic.dashToTargetDoor();
    announceMove(slot.animatronic, from, listener);
    slot.secondsAtDoor = 0.0;
}

void AnimatronicSystem::sendBackToStart(AnimatronicSlot& slot, IAnimatronicMoveListener& listener)
{
    const ERoom from = slot.animatronic.getRoom();
    slot.animatronic.returnToStart();
    announceMove(slot.animatronic, from, listener);
    slot.secondsAtDoor = 0.0;
    slot.secondsSinceMoveAttempt = 0.0;
}

void AnimatronicSystem::moveTowardDoor(Animatronic& animatronic, IAnimatronicMoveListener& listener)
{
    const std::vector<ERoom> options = animatronic.getMoveOptions();
    if (options.empty())
    {
        return;
    }

    const int lastIndex = static_cast<int>(options.size()) - 1;
    const int chosenIndex = std::clamp(randomGenerator_->nextInt(0, lastIndex), 0, lastIndex);
    const ERoom from = animatronic.getRoom();
    if (animatronic.moveTo(options[static_cast<std::size_t>(chosenIndex)]))
    {
        announceMove(animatronic, from, listener);
    }
}

bool AnimatronicSystem::rollSucceeds(int percent)
{
    return randomGenerator_->nextInt(1, 100) <= percent;
}