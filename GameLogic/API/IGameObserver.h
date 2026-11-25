#pragma once

#include "AnimatronicEnums.h"
#include "GameEnums.h"

class IGameObserver
{
public:
    virtual ~IGameObserver() = default;

    virtual void onGameStateChanged(EGameState state) = 0;
    virtual void onNightStarted(int night) = 0;
    virtual void onHourChanged(int hour) = 0;

    virtual void onPowerChanged(int percent) = 0;
    virtual void onPowerOutage() = 0;

    virtual void onDoorChanged(ESide side, EDoorState state) = 0;
    virtual void onLightChanged(ESide side, ELightState state) = 0;
    virtual void onMonitorChanged(EMonitorState state) = 0;
    virtual void onCameraSelected(ECamera camera) = 0;

    virtual void onAnimatronicMoved(EAnimatronicType type, ERoom from, ERoom to) = 0;
    virtual void onAnimatronicAttacked(EAnimatronicType type) = 0;
};
