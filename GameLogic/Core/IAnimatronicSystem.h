#pragma once

#include "../API/Enums.h"

namespace nightshift {

// Ce vede sistemul de animatronici din birou la fiecare actualizare.
struct OfficeSnapshot {
    bool leftDoorClosed = false;
    bool rightDoorClosed = false;
    bool monitorOpen = false;
    CameraId selectedCamera = CameraId::Cam1A;
    bool powerOut = false;
    int hoursPassed = 0;   // 0..6
};

// Interfața internă dintre Stefania (Core) și Vlad (Animatronics).
// NU face parte din API: interfața grafică și testele black-box nu o văd.
class IAnimatronicSystem {
public:
    virtual ~IAnimatronicSystem() = default;

    // Pregătește animatronicii pentru o noapte nouă.
    virtual void reset(int night) = 0;

    // Apelat de Game la fiecare actualizare, cât timp se joacă.
    virtual void update(double deltaSeconds, const OfficeSnapshot& office) = 0;

    // Pana de curent a început (pentru atacul final).
    virtual void onPowerOutage() = 0;

    // A atacat cineva? Dacă da, cine.
    virtual bool hasAttacked() const = 0;
    virtual AnimatronicId getAttacker() const = 0;

    virtual Room getRoom(AnimatronicId animatronic) const = 0;
};

} // namespace nightshift
