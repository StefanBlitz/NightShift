#include "UiGameObserver.h"
#include <utility>

UiGameObserver::UiGameObserver(Hud& hud, OfficeScreen& office, CameraScreen& cameras,
    std::function<void(EMonitorState)> onMonitorChanged)
    : hud_(hud)
    , office_(office)
    , cameras_(cameras)
    , monitorChanged_(std::move(onMonitorChanged))
{}

void UiGameObserver::onNightStarted(int night)
{
    hud_.setNight(night);
}

void UiGameObserver::onHourChanged(int hour)
{
    hud_.setHour(hour);
}

void UiGameObserver::onPowerChanged(int percent)
{
    hud_.setPower(percent);
}

void UiGameObserver::onGameStateChanged(EGameState) {}
void UiGameObserver::onPowerOutage() {}

void UiGameObserver::onDoorChanged(ESide side, EDoorState state)
{
    office_.setDoor(side, state);
}
void UiGameObserver::onLightChanged(ESide side, ELightState state)
{
    office_.setLight(side, state);
}

void UiGameObserver::onMonitorChanged(EMonitorState state)
{
    if (monitorChanged_)
    {
        monitorChanged_(state);
    }
}
void UiGameObserver::onCameraSelected(ECamera camera)
{
    cameras_.setSelectedCamera(camera);
}
void UiGameObserver::onAnimatronicMoved(EAnimatronicType, ERoom, ERoom) {}
void UiGameObserver::onAnimatronicAttacked(EAnimatronicType) {}