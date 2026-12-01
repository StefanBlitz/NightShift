#include "UiGameObserver.h"
#include <iostream>

UiGameObserver::UiGameObserver(Hud& hud)
    : hud_(hud)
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

void UiGameObserver::onGameStateChanged(EGameState state) { std::cout << "State: " << static_cast<int>(state) << '\n'; }
void UiGameObserver::onPowerOutage() {}
void UiGameObserver::onDoorChanged(ESide, EDoorState) {}
void UiGameObserver::onLightChanged(ESide, ELightState) {}
void UiGameObserver::onMonitorChanged(EMonitorState) {}
void UiGameObserver::onCameraSelected(ECamera) {}
void UiGameObserver::onAnimatronicMoved(EAnimatronicType, ERoom, ERoom) {}
void UiGameObserver::onAnimatronicAttacked(EAnimatronicType type) { std::cout << "Attack: " << static_cast<int>(type) << '\n'; }