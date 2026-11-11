#pragma once

#include "../API/Enums.h"

namespace nightshift {

// Biroul: 2 uși, 2 lumini și monitorul de camere.
// Toate metodele care schimbă ceva întorc true doar dacă starea chiar s-a schimbat.
class Office {
public:
    Office();

    void reset();

    bool toggleDoor(Side side);
    bool toggleLight(Side side);
    bool toggleMonitor();
    bool selectCamera(CameraId camera);  // doar cu monitorul deschis

    // Pana de curent: deschide ușile, stinge luminile, închide monitorul
    // și blochează toate dispozitivele până la noaptea următoare.
    void cutPower();

    bool isDoorClosed(Side side) const;
    bool isLightOn(Side side) const;
    bool isMonitorOpen() const;
    CameraId getSelectedCamera() const;
    bool isPowerOut() const;
    int getActiveDeviceCount() const;

private:
    static int index(Side side);

    bool m_doorClosed[2];
    bool m_lightOn[2];
    bool m_monitorOpen;
    CameraId m_selectedCamera;
    bool m_powerOut;
};

} // namespace nightshift
