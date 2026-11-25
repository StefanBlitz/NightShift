#pragma once

namespace GameConfig
{
    constexpr int nightCount = 5;
    constexpr int hoursPerNight = 6;
    constexpr double secondsPerHour = 90.0;
    constexpr double maxUpdateStepSeconds = 0.1;

    constexpr double basePowerPercentPerSecond = 0.08;
    constexpr double doorPowerPercentPerSecond = 0.10;
    constexpr double lightPowerPercentPerSecond = 0.06;
    constexpr double monitorPowerPercentPerSecond = 0.06;

    constexpr int baseAggressivenessPercent = 10;
    constexpr int aggressivenessPercentPerNight = 10;
    constexpr int aggressivenessPercentPerHour = 5;
}
