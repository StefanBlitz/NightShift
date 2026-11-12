#pragma once

#include <memory>

#include "Enums.h"
#include "IGameObserver.h"

namespace nightshift {

// Interfața jocului: singurul lucru pe care îl văd interfața grafică și testele.
// Clasa concretă (Core/Game) rămâne ascunsă; se obține prin createGame().
class IGame {
public:
    virtual ~IGame() = default;

    // --- Observatori ---
    virtual void addObserver(std::shared_ptr<IGameObserver> observer) = 0;
    virtual void removeObserver(const std::shared_ptr<IGameObserver>& observer) = 0;

    // --- Fluxul jocului ---
    virtual void startNewNight() = 0;   // începe de la noaptea 1
    virtual void continueNight() = 0;   // ultima noapte deblocată
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void returnToMenu() = 0;

    // Apelat la fiecare frame. Citește timpul din ITimeSource.
    virtual void update() = 0;

    // --- Acțiunile jucătorului ---
    virtual void toggleDoor(EOfficeSide side) = 0;
    virtual void toggleLight(EOfficeSide side) = 0;
    virtual void toggleMonitor() = 0;
    virtual void selectCamera(ECamera camera) = 0;

    // --- Interogări (pentru desenare) ---
    virtual EGameState getState() const = 0;
    virtual int getNight() const = 0;
    virtual int getHour() const = 0;          // 12, 1, ..., 6
    virtual int getPowerPercent() const = 0;  // 0..100
    virtual bool isDoorClosed(EOfficeSide side) const = 0;
    virtual bool isLightOn(EOfficeSide side) const = 0;
    virtual bool isMonitorOpen() const = 0;
    virtual ECamera getSelectedCamera() const = 0;
    virtual ERoom getAnimatronicRoom(EAnimatronicType animatronic) const = 0;
};

} // namespace nightshift
