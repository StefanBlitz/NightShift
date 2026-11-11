#pragma once

#include "GameConfig.h"

namespace nightshift {

// Ceasul nopții: avansează cu timpul primit și trece de la 12 AM la 6 AM.
class NightClock {
public:
    explicit NightClock(const GameConfig& config);

    void reset();

    // Avansează ceasul. Întoarce true dacă s-a schimbat ora.
    bool advance(double deltaSeconds);

    int getHoursPassed() const;   // 0..hoursPerNight
    int getDisplayHour() const;   // 12, 1, 2, ..., 6
    bool isNightOver() const;

private:
    const GameConfig& m_config;
    double m_elapsedSeconds = 0.0;
};

} // namespace nightshift
