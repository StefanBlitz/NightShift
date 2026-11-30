#include "Hud.h"

#include <string>

namespace
{
    constexpr unsigned hourSize = 72;
    constexpr unsigned infoSize = 48;
    const sf::Vector2f hourPosition(60.f, 30.f);
    const sf::Vector2f nightPosition(60.f, 110.f);
    const sf::Vector2f powerPosition(1540.f, 30.f);
}

Hud::Hud(const sf::Font& font)
    : hourText_(font, "", hourSize)
    , nightText_(font, "", infoSize)
    , powerText_(font, "", infoSize)
{
    hourText_.setPosition(hourPosition);
    nightText_.setPosition(nightPosition);
    powerText_.setPosition(powerPosition);

    setHour(0);
    setNight(1);
    setPower(100);
}

void Hud::setHour(int hour)
{
    const int displayHour = hour == 0 ? 12 : hour;
    hourText_.setString(std::to_string(displayHour) + " AM");
}

void Hud::setNight(int night)
{
    nightText_.setString("Night " + std::to_string(night));
}

void Hud::setPower(int percent)
{
    powerText_.setString("Power: " + std::to_string(percent) + "%");
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(hourText_);
    target.draw(nightText_);
    target.draw(powerText_);
}