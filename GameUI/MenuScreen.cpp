#include "MenuScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr unsigned titleSize = 144;
    constexpr float screenCenterX = 960.f;
    constexpr float titleY = 240.f;
    constexpr float firstButtonY = 450.f;
    constexpr float buttonSpacing = 30.f;
    const sf::Vector2f buttonSize(480.f, 90.f);
}

MenuScreen::MenuScreen(const sf::Font& font, MenuActions actions)
    : title_(font, "NIGHT SHIFT", titleSize)
{
    centerText(title_, { screenCenterX, titleY });

    addEntry(font, "New Night", std::move(actions.newNight));
    continueIndex_ = addEntry(font, "Continue", std::move(actions.continueNight));
    addEntry(font, "Settings", std::move(actions.settings));
    addEntry(font, "Exit", std::move(actions.exit));
}

std::size_t MenuScreen::addEntry(const sf::Font& font, const std::string& label, std::function<void()> action)
{
    const float y = firstButtonY + static_cast<float>(buttons_.size()) * (buttonSize.y + buttonSpacing);
    const sf::Vector2f position(screenCenterX - buttonSize.x / 2.f, y);
    return buttons_.add(Button(font, label, position, buttonSize), std::move(action));
}

void MenuScreen::setContinueEnabled(bool enabled)
{
    buttons_.at(continueIndex_).setEnabled(enabled);
}

void MenuScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void MenuScreen::update(double)
{}

void MenuScreen::draw(sf::RenderTarget& target) const
{
    target.draw(title_);
    buttons_.draw(target);
}