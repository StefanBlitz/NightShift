#pragma once

#include <SFML/Graphics.hpp>

class Hud
{
public:
    explicit Hud(const sf::Font& font);

    void setHour(int hour);
    void setNight(int night);
    void setPower(int percent);

    void draw(sf::RenderTarget& target) const;

private:
    sf::Text hourText_;
    sf::Text nightText_;
    sf::Text powerText_;
};