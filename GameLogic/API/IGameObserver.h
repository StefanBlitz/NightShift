#pragma once

#include "Enums.h"

namespace nightshift {

// Observatorul jocului (pattern-ul Observer).
// Interfața grafică implementează această clasă și primește evenimentele.
// Testele o implementează cu Google Mock.
class IGameObserver {
public:
    virtual ~IGameObserver() = default;

    virtual void onGameStateChanged(EGameState newState) = 0;
    virtual void onHourChanged(int hour) = 0;               // 12, 1, 2, ..., 6
    virtual void onPowerChanged(int powerPercent) = 0;      // 0..100
    virtual void onDoorChanged(EOfficeSide side, bool isClosed) = 0;
    virtual void onLightChanged(EOfficeSide side, bool isOn) = 0;
    virtual void onMonitorChanged(bool isOpen) = 0;
    virtual void onCameraChanged(ECamera camera) = 0;
    virtual void onAnimatronicMoved(EAnimatronicType animatronic, ERoom from, ERoom to) = 0;
    virtual void onPowerOutage() = 0;
    virtual void onJumpscare(EAnimatronicType attacker) = 0;
    virtual void onNightWon(int night) = 0;
};

} // namespace nightshift
