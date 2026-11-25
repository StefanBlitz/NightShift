#include "pch.h"
#include "PowerSupply.h"

#include <cmath>

PowerSupply::PowerSupply(ObserverRegistry& observers)
    : observers_(observers)
{
}

void PowerSupply::reset()
{
    setRemainingUnits(fullUnits);
}

void PowerSupply::consume(double deltaSeconds, double percentPerSecond)
{
    if (isOut() || !(deltaSeconds > 0.0))
    {
        return;
    }

    const double consumedUnits = deltaSeconds * percentPerSecond * static_cast<double>(unitsPerPercent);
    if (consumedUnits >= static_cast<double>(remainingUnits_))
    {
        setRemainingUnits(0);
    }
    else
    {
        setRemainingUnits(remainingUnits_ - std::llround(consumedUnits));
    }

    if (isOut())
    {
        observers_.notify(&IGameObserver::onPowerOutage);
    }
}

int PowerSupply::getPercent() const
{
    return static_cast<int>((remainingUnits_ + unitsPerPercent - 1) / unitsPerPercent);
}

bool PowerSupply::isOut() const
{
    return remainingUnits_ == 0;
}

void PowerSupply::setRemainingUnits(std::int64_t units)
{
    const int previousPercent = getPercent();
    remainingUnits_ = units;
    if (getPercent() != previousPercent)
    {
        observers_.notify(&IGameObserver::onPowerChanged, getPercent());
    }
}
