#pragma once

#include "GameConfig.h"

constexpr int calculateAggressivenessPercent(int night, int hour)
{
    return GameConfig::baseAggressivenessPercent
        + GameConfig::aggressivenessPercentPerNight * (night - 1)
        + GameConfig::aggressivenessPercentPerHour * hour;
}

static_assert(calculateAggressivenessPercent(GameConfig::nightCount, GameConfig::hoursPerNight - 1) <= 100,
              "Aggressiveness must stay a valid percentage for the whole game");
