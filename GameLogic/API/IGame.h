#pragma once

#include <vector>

#include "IGameSubject.h"

class IGame : public IGameSubject
{
public:
    virtual void startNewGame() = 0;
    virtual void continueGame() = 0;
    virtual void pause() = 0;
    virtual void resume() = 0;
    virtual void returnToMenu() = 0;

    virtual void update(double deltaSeconds) = 0;

    virtual void toggleDoor(ESide side) = 0;
    virtual void toggleLight(ESide side) = 0;
    virtual void toggleMonitor() = 0;
    virtual void selectCamera(ECamera camera) = 0;

    virtual EGameState getState() const = 0;
    virtual bool canContinue() const = 0;
    virtual int getNight() const = 0;
    virtual int getHour() const = 0;
    virtual int getPowerPercent() const = 0;
    virtual bool isPowerOut() const = 0;

    virtual EDoorState getDoorState(ESide side) const = 0;
    virtual ELightState getLightState(ESide side) const = 0;
    virtual EMonitorState getMonitorState() const = 0;
    virtual ECamera getSelectedCamera() const = 0;

    virtual std::vector<EAnimatronicType> getAnimatronicsOnCamera(ECamera camera) const = 0;
    virtual std::vector<EAnimatronicType> getAnimatronicsSeenAtDoor(ESide side) const = 0;
};
