#pragma once

#include <cstdint>

#include "ObserverRegistry.h"

class PowerSupply
{
public:
    explicit PowerSupply(ObserverRegistry& observers);

    void reset();
    void consume(double deltaSeconds, double percentPerSecond);

    int getPercent() const;
    bool isOut() const;

private:
    static constexpr std::int64_t unitsPerPercent = 1'000'000'000;
    static constexpr std::int64_t fullUnits = 100 * unitsPerPercent;

    void setRemainingUnits(std::int64_t units);

    ObserverRegistry& observers_;
    std::int64_t remainingUnits_ = fullUnits;
};
