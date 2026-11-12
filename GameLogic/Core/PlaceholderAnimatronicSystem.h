#pragma once

#include "IAnimatronicSystem.h"

namespace nightshift {

// TEMPORAR: stă în locul sistemului lui Vlad până când îl termină.
// Nu mută pe nimeni și nu atacă niciodată.
// Se șterge când Vlad adaugă implementarea reală (vezi GameFactory.cpp).
class PlaceholderAnimatronicSystem : public IAnimatronicSystem {
public:
    void startNight(int) override {}
    void update(double, int) override {}
    void onPowerOutage() override {}
    std::optional<EAnimatronicType> getAttack() const override { return std::nullopt; }
    ERoom getRoom(EAnimatronicType animatronic) const override {
        return animatronic == EAnimatronicType::Foxy ? ERoom::PirateCove : ERoom::ShowStage;
    }
};

} // namespace nightshift
