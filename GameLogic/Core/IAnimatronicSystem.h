#pragma once

#include <optional>

#include "../API/Enums.h"

namespace nightshift {

// Interfața internă dintre Stefania (Core) și Vlad (Animatronics).
// NU face parte din API: interfața grafică și testele black-box nu o văd.
// Starea biroului o citește prin IOfficeState, iar mutările le anunță
// prin IGameEventNotifier (ambele primite în GameFactory.cpp).
class IAnimatronicSystem {
public:
    virtual ~IAnimatronicSystem() = default;

    // Pregătește animatronicii pentru o noapte nouă.
    virtual void startNight(int night) = 0;

    // Apelat de Game la fiecare actualizare, cât timp se joacă.
    // hoursPassed: câte ore au trecut din noapte (0..6).
    virtual void update(double deltaSeconds, int hoursPassed) = 0;

    // Pana de curent a început (pentru atacul final).
    virtual void onPowerOutage() = 0;

    // Cine a atacat; nimic dacă nu a atacat nimeni.
    virtual std::optional<EAnimatronicType> getAttack() const = 0;

    virtual ERoom getRoom(EAnimatronicType animatronic) const = 0;
};

} // namespace nightshift
