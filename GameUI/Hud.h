#pragma once

#include <array>

#include <SFML/Graphics.hpp>

class Hud
{
public:
    explicit Hud(const sf::Font& font);

    void setHour(int hour);
    void setNight(int night);
    void setPower(int percent);
    void setUsage(int bars);

    void draw(sf::RenderTarget& target) const;

private:
    sf::Text hourText_;
    sf::Text nightText_;
    sf::Text powerText_;
    sf::Text usageText_;
    std::array<sf::RectangleShape, 5> usageBars_;
    int usage_ = 1;
};