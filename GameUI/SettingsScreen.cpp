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
    , fullscreen_(fullscreen)
    , onFullscreenChanged_(std::move(onFullscreenChanged))
{
    centerText(title_, titleCenter);

    fullscreenIndex_ = buttons_.add(
        Button(font, fullscreenLabel(fullscreen_), fullscreenPosition, fullscreenSize),
        [this] { toggleFullscreen(); });
    buttons_.add(Button(font, "Back", backPosition, backSize), std::move(onBack));
}

void SettingsScreen::toggleFullscreen()
{
    fullscreen_ = !fullscreen_;
    buttons_.at(fullscreenIndex_).setLabel(fullscreenLabel(fullscreen_));
    if (onFullscreenChanged_)
    {
        onFullscreenChanged_(fullscreen_);
    }
}

void SettingsScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void SettingsScreen::update(double)
{}

void SettingsScreen::draw(sf::RenderTarget& target) const
{
    target.draw(title_);
    buttons_.draw(target);
}