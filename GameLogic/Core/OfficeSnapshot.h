#pragma once

#include <optional>

#include "../API/AnimatronicEnums.h"
#include "../API/GameEnums.h"

struct OfficeSnapshot
{
    int aggressivenessPercent = 0;
    EDoorState leftDoor = EDoorState::Open;
    EDoorState rightDoor = EDoorState::Open;
    std::optional<ECamera> watchedCamera;
    bool isPowerOut = false;
};
