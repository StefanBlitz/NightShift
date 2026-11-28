#include "SettingsScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr unsigned titleSize = 108;
    const sf::Vector2f titleCenter(960.f, 180.f);
    const sf::Vector2f fullscreenPosition(660.f, 420.f);
    const sf::Vector2f fullscreenSize(600.f, 90.f);
    const sf::Vector2f backPosition(720.f, 900.f);
    const sf::Vector2f backSize(480.f, 90.f);

    const char* fullscreenLabel(bool fullscreen)
    {
        return fullscreen ? "Fullscreen: On" : "Fullscreen: Off";
    }
}

SettingsScreen::SettingsScreen(const sf::Font& font, bool fullscreen,
    std::function<void(bool)> onFullscreenChanged, std::function<void()> onBack)
    : title_(font, "SETTINGS", titleSize)
    , fullscreenButton_(font, fullscreenLabel(fullscreen), fullscreenPosition, fullscreenSize)
    , backButton_(font, "Back", backPosition, backSize)
    , fullscreen_(fullscreen)
    , onFullscreenChanged_(std::move(onFullscreenChanged))
    , onBack_(std::move(onBack))
{
    centerText(title_, titleCenter);
}

void SettingsScreen::toggleFullscreen()
{
    fullscreen_ = !fullscreen_;
    fullscreenButton_.setLabel(fullscreenLabel(fullscreen_));
    if (onFullscreenChanged_)
    {
        onFullscreenChanged_(fullscreen_);
    }
}

void SettingsScreen::handleEvent(const sf::Event& event)
{
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        const sf::Vector2f point(moved->position);
        fullscreenButton_.setHovered(fullscreenButton_.contains(point));
        backButton_.setHovered(backButton_.contains(point));
    }
    else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button != sf::Mouse::Button::Left)
        {
            return;
        }

        const sf::Vector2f point(pressed->position);
        if (fullscreenButton_.contains(point))
        {
            toggleFullscreen();
        }
        else if (backButton_.contains(point) && onBack_)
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
    fullscreenButton_.draw(target);
    backButton_.draw(target);
}