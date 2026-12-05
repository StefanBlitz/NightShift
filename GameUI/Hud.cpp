#include "Hud.h"

#include <algorithm>
#include <cstddef>
#include <string>

namespace
{
    constexpr unsigned hourSize = 72;
    constexpr unsigned infoSize = 48;
    const sf::Vector2f hourPosition(60.f, 30.f);
    const sf::Vector2f nightPosition(60.f, 110.f);
    const sf::Vector2f powerPosition(1540.f, 30.f);

    const sf::Vector2f usagePosition(1540.f, 95.f);
    const sf::Vector2f firstBarPosition(1690.f, 105.f);
    const sf::Vector2f barSize(28.f, 40.f);
    constexpr float barGap = 8.f;
    const std::array<sf::Color, 5> barColors = {
        sf::Color(60, 180, 60), sf::Color(60, 180, 60), sf::Color(210, 190, 40),
        sf::Color(210, 60, 40), sf::Color(210, 60, 40) };
}

Hud::Hud(const sf::Font& font)
    : hourText_(font, "", hourSize)
    , nightText_(font, "", infoSize)
    , powerText_(font, "", infoSize)
    , usageText_(font, "Usage:", infoSize)
{
    hourText_.setPosition(hourPosition);
    nightText_.setPosition(nightPosition);
    powerText_.setPosition(powerPosition);
    usageText_.setPosition(usagePosition);

    for (std::size_t i = 0; i < usageBars_.size(); ++i)
    {
        usageBars_[i].setSize(barSize);
        usageBars_[i].setFillColor(barColors[i]);
        usageBars_[i].setPosition(firstBarPosition + sf::Vector2f(static_cast<float>(i) * (barSize.x + barGap), 0.f));
    }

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

void Hud::setUsage(int bars)
{
    usage_ = std::clamp(bars, 0, static_cast<int>(usageBars_.size()));
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(hourText_);
    target.draw(nightText_);
    target.draw(powerText_);

    target.draw(usageText_);
    for (int i = 0; i < usage_; ++i)
    {
        target.draw(usageBars_[i]);
    }
}