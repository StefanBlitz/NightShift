#pragma once

#include <optional>

#include "../API/Enums.h"

namespace nightshift {

// Interfața internă prin care sistemul de animatronici (Vlad) citește biroul.
// NU face parte din API. O implementează Office.
class IOfficeState {
public:
    virtual ~IOfficeState() = default;

    virtual bool isDoorClosed(EOfficeSide side) const = 0;
    virtual bool isLightOn(EOfficeSide side) const = 0;

    // Camera la care se uită jucătorul; nimic dacă monitorul e închis.
    virtual std::optional<ECamera> getWatchedCamera() const = 0;

    virtual bool isPowerOut() const = 0;
};

} // namespace nightshift
