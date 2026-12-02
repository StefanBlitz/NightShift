#include "UiGameObserver.h"
#include <utility>

namespace
{
    std::size_t indexOf(ESide side)
    {
        return side == ESide::Left ? 0 : 1;
    }
}

UiGameObserver::UiGameObserver(const IGame& game, Hud& hud, OfficeScreen& office, CameraScreen& cameras,
    ObserverCallbacks callbacks)
    : game_(game)
    , hud_(hud)
    , office_(office)
    , cameras_(cameras)
    , callbacks_(std::move(callbacks))
{}

void UiGameObserver::onNightStarted(int night)
{
    office_.setPowerOut(false);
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

void UiGameObserver::onGameStateChanged(EGameState state)
{
    if (callbacks_.stateChanged)
    {
        callbacks_.stateChanged(state);
    }
}

void UiGameObserver::onPowerOutage()
{
    office_.setPowerOut(true);
}

void UiGameObserver::onDoorChanged(ESide side, EDoorState state)
{
    doorsClosed_[indexOf(side)] = state == EDoorState::Closed;
    refreshUsage();
    office_.setDoor(side, state);
    if (callbacks_.playSound)
    {
        callbacks_.playSound("door.mp3");
    }
}

void UiGameObserver::onLightChanged(ESide side, ELightState state)
{
    lightsOn_[indexOf(side)] = state == ELightState::On;
    refreshUsage();
    office_.setLight(side, state);
    refreshAnimatronics();
}

void UiGameObserver::onMonitorChanged(EMonitorState state)
{
    monitorOpen_ = state == EMonitorState::Open;
    refreshUsage();
    if (callbacks_.monitorChanged)
    {
        callbacks_.monitorChanged(state);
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

void UiGameObserver::onAnimatronicAttacked(EAnimatronicType type)
{
    if (callbacks_.attacked)
    {
        callbacks_.attacked(type);
    }
}

void UiGameObserver::refreshAnimatronics()
{
    cameras_.setAnimatronics(game_.getAnimatronicsOnCamera(game_.getSelectedCamera()));
    office_.setAnimatronicsAtDoor(ESide::Left, game_.getAnimatronicsSeenAtDoor(ESide::Left));
    office_.setAnimatronicsAtDoor(ESide::Right, game_.getAnimatronicsSeenAtDoor(ESide::Right));
}

void UiGameObserver::refreshUsage()
{
    int bars = 1;
    for (std::size_t i = 0; i < 2; ++i)
    {
        bars += doorsClosed_[i] ? 1 : 0;
        bars += lightsOn_[i] ? 1 : 0;
    }
    bars += monitorOpen_ ? 1 : 0;
    hud_.setUsage(bars);
}