#pragma once

#include "IAnimatronicSystem.h"

namespace nightshift {

// TEMPORAR: stă în locul sistemului lui Vlad până când îl termină.
// Nu mută pe nimeni și nu atacă niciodată.
// Se șterge când Vlad adaugă implementarea reală (vezi GameFactory.cpp).
class PlaceholderAnimatronicSystem : public IAnimatronicSystem {
public:
    void reset(int) override {}
    void update(double, const OfficeSnapshot&) override {}
    void onPowerOutage() override {}
    bool hasAttacked() const override { return false; }
    AnimatronicId getAttacker() const override { return AnimatronicId::Freddy; }
    Room getRoom(AnimatronicId animatronic) const override {
        return animatronic == AnimatronicId::Foxy ? Room::PirateCove : Room::ShowStage;
    }
};

} // namespace nightshift
