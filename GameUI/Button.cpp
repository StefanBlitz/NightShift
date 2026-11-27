#include "Button.h"

#include "UiHelpers.h"

namespace
{
    constexpr unsigned labelSize = 40;
    constexpr float outlineThickness = 2.f;

    const sf::Color normalFill(30, 30, 30);
    const sf::Color hoveredFill(110, 0, 0);
    const sf::Color outlineColor(200, 200, 200);
    const sf::Color enabledTextColor(255, 255, 255);
    const sf::Color disabledTextColor(90, 90, 90);
}

Button::Button(const sf::Font& font, const std::string& label, sf::Vector2f position, sf::Vector2f size)
    : label_(font, label, labelSize)
{
    background_.setPosition(position);
    background_.setSize(size);
    background_.setOutlineThickness(outlineThickness);
    background_.setOutlineColor(outlineColor);
    centerText(label_, position + size / 2.f);
    refreshColors();
}

bool Button::contains(sf::Vector2f point) const
{
    return background_.getGlobalBounds().contains(point);
}

void Button::setHovered(bool hovered)
{
    hovered_ = hovered;
    refreshColors();
}

void Button::setEnabled(bool enabled)
{
    enabled_ = enabled;
    refreshColors();
}

bool Button::isEnabled() const
{
    return enabled_;
}

void Button::draw(sf::RenderTarget& target) const
{
    target.draw(background_);
    target.draw(label_);
}

void Button::refreshColors()
{
    background_.setFillColor(enabled_ && hovered_ ? hoveredFill : normalFill);
    label_.setFillColor(enabled_ ? enabledTextColor : disabledTextColor);
}