#pragma once

#include <optional>
#include <vector>

#include "IAnimatronicMoveListener.h"
#include "OfficeSnapshot.h"

class IAnimatronicSystem
{
public:
    virtual ~IAnimatronicSystem() = default;

    virtual void startNight() = 0;

    virtual std::optional<EAnimatronicType> update(double deltaSeconds, const OfficeSnapshot& office,
                                                   IAnimatronicMoveListener& listener) = 0;

    virtual std::vector<EAnimatronicType> getAnimatronicsIn(ERoom room) const = 0;
    virtual std::vector<EAnimatronicType> getAnimatronicsOn(ECamera camera) const = 0;
};
