#pragma once

#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "../API/IRandomGenerator.h"
#include "../Core/IAnimatronicSystem.h"
#include "Animatronic.h"
#include "BuildingMap.h"

class AnimatronicSystem final : public IAnimatronicSystem
{
public:
    explicit AnimatronicSystem(std::shared_ptr<IRandomGenerator> randomGenerator);
    AnimatronicSystem(const AnimatronicSystem&) = delete;
    AnimatronicSystem& operator=(const AnimatronicSystem&) = delete;

    void startNight() override;

    std::optional<EAnimatronicType> update(double deltaSeconds, const OfficeSnapshot& office,
        IAnimatronicMoveListener& listener) override;

    std::vector<EAnimatronicType> getAnimatronicsIn(ERoom room) const override;
    std::vector<EAnimatronicType> getAnimatronicsOn(ECamera camera) const override;

private:
    struct AnimatronicSlot
    {
        explicit AnimatronicSlot(Animatronic&& movedAnimatronic)
            : animatronic(std::move(movedAnimatronic))
        {
        }

        Animatronic animatronic;
        double secondsSinceMoveAttempt = 0.0;
        double secondsAtDoor = 0.0;
    };

    void addAnimatronic(EAnimatronicType type, std::unique_ptr<IAnimatronicBehavior> behavior);

    std::optional<EAnimatronicType> updatePowerOutAttack(double deltaSeconds, const OfficeSnapshot& office);
    std::optional<EAnimatronicType> updateAnimatronic(AnimatronicSlot& slot, double deltaSeconds,
        const OfficeSnapshot& office, IAnimatronicMoveListener& listener);
    std::optional<EAnimatronicType> updateAtDoor(AnimatronicSlot& slot, double deltaSeconds,
        const OfficeSnapshot& office, IAnimatronicMoveListener& listener);

    void dashToDoor(AnimatronicSlot& slot, IAnimatronicMoveListener& listener);
    void sendBackToStart(AnimatronicSlot& slot, IAnimatronicMoveListener& listener);
    void moveTowardDoor(Animatronic& animatronic, IAnimatronicMoveListener& listener);
    bool rollSucceeds(int percent);

    std::shared_ptr<IRandomGenerator> randomGenerator_;
    BuildingMap map_;
    std::vector<AnimatronicSlot> slots_;
    double powerOutSeconds_ = 0.0;
    std::optional<int> powerOutAttackDelaySeconds_;
};