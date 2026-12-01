#pragma once

#include "Hud.h"
#include "IGameObserver.h"
#include "OfficeScreen.h"
#include <functional>
#include "CameraScreen.h"
#include "IGame.h"

class UiGameObserver : public IGameObserver
{
public:
    UiGameObserver(const IGame& game, Hud& hud, OfficeScreen& office, CameraScreen& cameras,
        std::function<void(EMonitorState)> onMonitorChanged);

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
    const IGame& game_;
    Hud& hud_;
    OfficeScreen& office_;
    CameraScreen& cameras_;
    std::function<void(EMonitorState)> monitorChanged_;
    void refreshAnimatronics();
};