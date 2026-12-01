#include "UiGameObserver.h"
#include <utility>

UiGameObserver::UiGameObserver(const IGame& game, Hud& hud, OfficeScreen& office, CameraScreen& cameras,
    std::function<void(EMonitorState)> onMonitorChanged)
    : game_(game)
    , hud_(hud)
    , office_(office)
    , cameras_(cameras)
    , monitorChanged_(std::move(onMonitorChanged))
{}

void UiGameObserver::onNightStarted(int night)
{
    hud_.setNight(night);
    refreshAnimatronics();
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
    refreshAnimatronics();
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
    refreshAnimatronics();
}
void UiGameObserver::onAnimatronicMoved(EAnimatronicType, ERoom, ERoom)
{
    refreshAnimatronics();
}
void UiGameObserver::onAnimatronicAttacked(EAnimatronicType) {}

void UiGameObserver::refreshAnimatronics()
{
    cameras_.setAnimatronics(game_.getAnimatronicsOnCamera(game_.getSelectedCamera()));
    office_.setAnimatronicsAtDoor(ESide::Left, game_.getAnimatronicsSeenAtDoor(ESide::Left));
    office_.setAnimatronicsAtDoor(ESide::Right, game_.getAnimatronicsSeenAtDoor(ESide::Right));
}