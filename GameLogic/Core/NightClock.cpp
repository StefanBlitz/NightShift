#include "pch.h"
#include "NightClock.h"

#include <cmath>

#include "GameConfig.h"

namespace
{
    constexpr std::chrono::microseconds hourDuration =
        std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::duration<double>(GameConfig::secondsPerHour));
    constexpr std::chrono::microseconds nightDuration = hourDuration * GameConfig::hoursPerNight;

    double toSeconds(std::chrono::microseconds duration)
    {
        return std::chrono::duration<double>(duration).count();
    }

    std::chrono::microseconds toMicroseconds(double seconds)
    {
        return std::chrono::microseconds(std::llround(seconds * std::micro::den));
    }
}

void NightClock::reset()
{
    elapsed_ = std::chrono::microseconds{ 0 };
}

int NightClock::advance(double deltaSeconds)
{
    if (!(deltaSeconds > 0.0))
    {
        return 0;
    }

    const int previousHour = getHour();
    const std::chrono::microseconds remaining = nightDuration - elapsed_;
    if (deltaSeconds >= toSeconds(remaining))
    {
        elapsed_ = nightDuration;
    }
    else
    {
        elapsed_ += toMicroseconds(deltaSeconds);
    }
    return getHour() - previousHour;
}

int NightClock::getHour() const
{
    return static_cast<int>(elapsed_ / hourDuration);
}

bool NightClock::isNightOver() const
{
    return elapsed_ >= nightDuration;
}
