#pragma once

#include <string>

#include <SFML/Graphics.hpp>

class Button
{
public:
    Button(const sf::Font& font, const std::string& label, sf::Vector2f position, sf::Vector2f size);

    bool contains(sf::Vector2f point) const;
    void setHovered(bool hovered);
    void setEnabled(bool enabled);
    bool isEnabled() const;
    void setLabel(const std::string& label);

    void draw(sf::RenderTarget& target) const;

private:
    void refreshColors();

    sf::RectangleShape background_;
    sf::Text label_;
    bool hovered_ = false;
    bool enabled_ = true;
};