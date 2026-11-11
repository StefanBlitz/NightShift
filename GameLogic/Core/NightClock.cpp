#include "NightClock.h"

#include <algorithm>

namespace nightshift {

NightClock::NightClock(const GameConfig& config) : m_config(config) {}

void NightClock::reset() {
    m_elapsedSeconds = 0.0;
}

bool NightClock::advance(double deltaSeconds) {
    if (deltaSeconds <= 0.0 || isNightOver()) {
        return false;
    }
    const int hourBefore = getHoursPassed();
    const double nightLength = m_config.secondsPerHour * m_config.hoursPerNight;
    m_elapsedSeconds = std::min(m_elapsedSeconds + deltaSeconds, nightLength);
    return getHoursPassed() != hourBefore;
}

int NightClock::getHoursPassed() const {
    const int hours = static_cast<int>(m_elapsedSeconds / m_config.secondsPerHour);
    return std::min(hours, m_config.hoursPerNight);
}

int NightClock::getDisplayHour() const {
    const int hours = getHoursPassed();
    return hours == 0 ? 12 : hours;
}

bool NightClock::isNightOver() const {
    return getHoursPassed() >= m_config.hoursPerNight;
}

} // namespace nightshift
