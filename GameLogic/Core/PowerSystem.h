#pragma once

#include "GameConfig.h"

namespace nightshift {

// Energia: consum de bază + consum pentru fiecare dispozitiv pornit.
class PowerSystem {
public:
    explicit PowerSystem(const GameConfig& config);

    void reset();

    // Scade energia pentru timpul trecut și numărul de dispozitive pornite.
    void drain(double deltaSeconds, int activeDevices);

    double getPower() const;
    int getPercent() const;   // rotunjit în sus: arată 0 doar când e chiar gol
    bool isEmpty() const;

private:
    const GameConfig& m_config;
    double m_power = 0.0;
};

} // namespace nightshift
