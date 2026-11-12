#include "Office.h"

namespace nightshift {

Office::Office() {
    reset();
}

void Office::reset() {
    m_doorClosed[0] = m_doorClosed[1] = false;
    m_lightOn[0] = m_lightOn[1] = false;
    m_monitorOpen = false;
    m_selectedCamera = ECamera::Cam1A;
    m_powerOut = false;
}

int Office::index(EOfficeSide side) {
    return side == EOfficeSide::Left ? 0 : 1;
}

bool Office::toggleDoor(EOfficeSide side) {
    if (m_powerOut) {
        return false;
    }
    m_doorClosed[index(side)] = !m_doorClosed[index(side)];
    return true;
}

bool Office::toggleLight(EOfficeSide side) {
    if (m_powerOut) {
        return false;
    }
    m_lightOn[index(side)] = !m_lightOn[index(side)];
    return true;
}

bool Office::toggleMonitor() {
    if (m_powerOut) {
        return false;
    }
    m_monitorOpen = !m_monitorOpen;
    return true;
}

bool Office::selectCamera(ECamera camera) {
    if (m_powerOut || !m_monitorOpen || camera == m_selectedCamera) {
        return false;
    }
    m_selectedCamera = camera;
    return true;
}

void Office::cutPower() {
    m_doorClosed[0] = m_doorClosed[1] = false;
    m_lightOn[0] = m_lightOn[1] = false;
    m_monitorOpen = false;
    m_powerOut = true;
}

bool Office::isDoorClosed(EOfficeSide side) const {
    return m_doorClosed[index(side)];
}

bool Office::isLightOn(EOfficeSide side) const {
    return m_lightOn[index(side)];
}

bool Office::isMonitorOpen() const {
    return m_monitorOpen;
}

ECamera Office::getSelectedCamera() const {
    return m_selectedCamera;
}

std::optional<ECamera> Office::getWatchedCamera() const {
    if (!m_monitorOpen) {
        return std::nullopt;
    }
    return m_selectedCamera;
}

bool Office::isPowerOut() const {
    return m_powerOut;
}

int Office::getActiveDeviceCount() const {
    int count = 0;
    for (int i = 0; i < 2; ++i) {
        count += m_doorClosed[i] ? 1 : 0;
        count += m_lightOn[i] ? 1 : 0;
    }
    count += m_monitorOpen ? 1 : 0;
    return count;
}

} // namespace nightshift
