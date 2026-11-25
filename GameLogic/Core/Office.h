#pragma once

#include <array>
#include <optional>

#include "../API/AnimatronicEnums.h"
#include "../API/GameEnums.h"
#include "ObserverRegistry.h"
#include "PowerSupply.h"

class Office
{
public:
    Office(ObserverRegistry& observers, const PowerSupply& powerSupply);

    void reset();
    void switchEverythingOff();

    void toggleDoor(ESide side);
    void toggleLight(ESide side);
    void toggleMonitor();
    void selectCamera(ECamera camera);

    EDoorState getDoorState(ESide side) const;
    ELightState getLightState(ESide side) const;
    EMonitorState getMonitorState() const;
    ECamera getSelectedCamera() const;
    std::optional<ECamera> getWatchedCamera() const;
    double getPowerUsagePercentPerSecond() const;

private:
    template <typename Value, typename... EventParameters, typename... Context>
    void change(Value& current, Value next, void (IGameObserver::*event)(EventParameters...), const Context&... context);

    ObserverRegistry& observers_;
    const PowerSupply& powerSupply_;
    std::array<EDoorState, 2> doors_{ EDoorState::Open, EDoorState::Open };
    std::array<ELightState, 2> lights_{ ELightState::Off, ELightState::Off };
    EMonitorState monitor_ = EMonitorState::Closed;
    ECamera selectedCamera_{};
};
