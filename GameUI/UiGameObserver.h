#pragma once

#include "Hud.h"
#include "IGameObserver.h"

class UiGameObserver : public IGameObserver
{
public:
    explicit UiGameObserver(Hud& hud);

    void onGameStateChanged(EGameState state) override;
    void onNightStarted(int night) override;
    void onHourChanged(int hour) override;

    void onPowerChanged(int percent) override;
    void onPowerOutage() override;

    void onDoorChanged(ESide side, EDoorState state) override;
    void onLightChanged(ESide side, ELightState state) override;
    void onMonitorChanged(EMonitorState state) override;
    void onCameraSelected(ECamera camera) override;

    void onAnimatronicMoved(EAnimatronicType type, ERoom from, ERoom to) override;
    void onAnimatronicAttacked(EAnimatronicType type) override;

private:
    Hud& hud_;
};