#include "SettingsScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr unsigned titleSize = 72;
    const sf::Vector2f titleCenter(640.f, 120.f);
    const sf::Vector2f backPosition(480.f, 600.f);
    const sf::Vector2f backSize(320.f, 60.f);
}

SettingsScreen::SettingsScreen(const sf::Font& font, std::function<void()> onBack)
    : title_(font, "SETTINGS", titleSize)
    , backButton_(font, "Back", backPosition, backSize)
    , onBack_(std::move(onBack))
{
    centerText(title_, titleCenter);
}

void SettingsScreen::handleEvent(const sf::Event& event)
{
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        backButton_.setHovered(backButton_.contains(sf::Vector2f(moved->position)));
    }
    else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left
            && backButton_.contains(sf::Vector2f(pressed->position)) && onBack_)
        {
            onBack_();
        }
    }
}

void SettingsScreen::update(double)
{}

void SettingsScreen::draw(sf::RenderTarget& target) const
{
    target.draw(title_);
    backButton_.draw(target);
}