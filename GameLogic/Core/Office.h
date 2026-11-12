#pragma once

#include "../API/Enums.h"
#include "IOfficeState.h"

namespace nightshift {

// Biroul: 2 uși, 2 lumini și monitorul de camere.
// Toate metodele care schimbă ceva întorc true doar dacă starea chiar s-a schimbat.
class Office : public IOfficeState {
public:
    Office();

    void reset();

    bool toggleDoor(EOfficeSide side);
    bool toggleLight(EOfficeSide side);
    bool toggleMonitor();
    bool selectCamera(ECamera camera);  // doar cu monitorul deschis

    // Pana de curent: deschide ușile, stinge luminile, închide monitorul
    // și blochează toate dispozitivele până la noaptea următoare.
    void cutPower();

    // --- IOfficeState ---
    bool isDoorClosed(EOfficeSide side) const override;
    bool isLightOn(EOfficeSide side) const override;
    std::optional<ECamera> getWatchedCamera() const override;
    bool isPowerOut() const override;

    bool isMonitorOpen() const;
    ECamera getSelectedCamera() const;
    int getActiveDeviceCount() const;

private:
    static int index(EOfficeSide side);

    bool m_doorClosed[2];
    bool m_lightOn[2];
    bool m_monitorOpen;
    ECamera m_selectedCamera;
    bool m_powerOut;
};

} // namespace nightshift
