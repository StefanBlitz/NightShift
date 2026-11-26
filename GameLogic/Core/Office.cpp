#include "pch.h"
#include "Office.h"

#include <algorithm>
#include <cstddef>

#include "GameConfig.h"

namespace
{
    constexpr std::array<ESide, 2> allSides{ ESide::Left, ESide::Right };

    std::size_t indexOf(ESide side)
    {
        return static_cast<std::size_t>(side);
    }

    template <typename State>
    State opposite(State current, State first, State second)
    {
        return current == first ? second : first;
    }

    template <typename State>
    double usageOf(const std::array<State, 2>& devices, State activeState, double usagePerDevice)
    {
        return usagePerDevice * static_cast<double>(std::count(devices.begin(), devices.end(), activeState));
    }
}

template <typename Value, typename... EventParameters, typename... Context>
void Office::change(Value& current, Value next, void (IGameObserver::*event)(EventParameters...), const Context&... context)
{
    if (current == next)
    {
        return;
    }
    current = next;
    observers_.notify(event, context..., next);
}

Office::Office(ObserverRegistry& observers, const PowerSupply& powerSupply)
    : observers_(observers)
    , powerSupply_(powerSupply)
{
}

void Office::reset()
{
    switchEverythingOff();
    change(selectedCamera_, ECamera{}, &IGameObserver::onCameraSelected);
}

void Office::switchEverythingOff()
{
    for (const ESide side : allSides)
    {
        change(doors_[indexOf(side)], EDoorState::Open, &IGameObserver::onDoorChanged, side);
        change(lights_[indexOf(side)], ELightState::Off, &IGameObserver::onLightChanged, side);
    }
    change(monitor_, EMonitorState::Closed, &IGameObserver::onMonitorChanged);
}

void Office::toggleDoor(ESide side)
{
    if (!powerSupply_.isOut())
    {
        EDoorState& door = doors_[indexOf(side)];
        change(door, opposite(door, EDoorState::Open, EDoorState::Closed), &IGameObserver::onDoorChanged, side);
    }
}

void Office::toggleLight(ESide side)
{
    if (!powerSupply_.isOut())
    {
        ELightState& light = lights_[indexOf(side)];
        change(light, opposite(light, ELightState::Off, ELightState::On), &IGameObserver::onLightChanged, side);
    }
}

void Office::toggleMonitor()
{
    if (!powerSupply_.isOut())
    {
        change(monitor_, opposite(monitor_, EMonitorState::Closed, EMonitorState::Open), &IGameObserver::onMonitorChanged);
    }
}

void Office::selectCamera(ECamera camera)
{
    if (getWatchedCamera().has_value())
    {
        change(selectedCamera_, camera, &IGameObserver::onCameraSelected);
    }
}

EDoorState Office::getDoorState(ESide side) const
{
    return doors_[indexOf(side)];
}

ELightState Office::getLightState(ESide side) const
{
    return lights_[indexOf(side)];
}

EMonitorState Office::getMonitorState() const
{
    return monitor_;
}

ECamera Office::getSelectedCamera() const
{
    return selectedCamera_;
}

std::optional<ECamera> Office::getWatchedCamera() const
{
    if (monitor_ == EMonitorState::Closed || powerSupply_.isOut())
    {
        return std::nullopt;
    }
    return selectedCamera_;
}

double Office::getPowerUsagePercentPerSecond() const
{
    const double monitorUsage = monitor_ == EMonitorState::Open ? GameConfig::monitorPowerPercentPerSecond : 0.0;
    return GameConfig::basePowerPercentPerSecond
        + usageOf(doors_, EDoorState::Closed, GameConfig::doorPowerPercentPerSecond)
        + usageOf(lights_, ELightState::On, GameConfig::lightPowerPercentPerSecond)
        + monitorUsage;
}
