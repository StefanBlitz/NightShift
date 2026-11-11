#include "PowerSystem.h"

#include <algorithm>
#include <cmath>

namespace nightshift {

PowerSystem::PowerSystem(const GameConfig& config) : m_config(config) {
    reset();
}

void PowerSystem::reset() {
    m_power = m_config.startPower;
}

void PowerSystem::drain(double deltaSeconds, int activeDevices) {
    if (deltaSeconds <= 0.0 || isEmpty()) {
        return;
    }
    const double drainPerSecond =
        m_config.baseDrainPerSecond + m_config.deviceDrainPerSecond * activeDevices;
    m_power = std::max(0.0, m_power - drainPerSecond * deltaSeconds);
}

double PowerSystem::getPower() const {
    return m_power;
}

int PowerSystem::getPercent() const {
    return static_cast<int>(std::ceil(m_power));
}

bool PowerSystem::isEmpty() const {
    return m_power <= 0.0;
}

} // namespace nightshift
