#include "MenuScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr unsigned titleSize = 96;
    constexpr float screenCenterX = 640.f;
    constexpr float titleY = 160.f;
    constexpr float firstButtonY = 300.f;
    constexpr float buttonSpacing = 20.f;
    const sf::Vector2f buttonSize(320.f, 60.f);

    // pozitia butonului "Continua" in ordinea din constructor
    constexpr std::size_t continueEntryIndex = 1;
}

MenuScreen::MenuScreen(const sf::Font& font, MenuActions actions)
    : title_(font, "NIGHT SHIFT", titleSize)
{
    centerText(title_, { screenCenterX, titleY });

    addEntry(font, "New Night", std::move(actions.newNight));
    addEntry(font, "Continue", std::move(actions.continueNight));
    addEntry(font, "Settings", std::move(actions.settings));
    addEntry(font, "Exit", std::move(actions.exit));
}

void MenuScreen::addEntry(const sf::Font& font, const std::string& label, std::function<void()> action)
{
    const float y = firstButtonY + static_cast<float>(entries_.size()) * (buttonSize.y + buttonSpacing);
    const sf::Vector2f position(screenCenterX - buttonSize.x / 2.f, y);
    entries_.push_back({ Button(font, label, position, buttonSize), std::move(action) });
}

void MenuScreen::setContinueEnabled(bool enabled)
{
    entries_[continueEntryIndex].button.setEnabled(enabled);
}

void MenuScreen::handleEvent(const sf::Event& event)
{
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        const sf::Vector2f point(moved->position);
        for (auto& entry : entries_)
        {
            entry.button.setHovered(entry.button.contains(point));
        }
    }
    else if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button != sf::Mouse::Button::Left)
        {
            return;
        }

        const sf::Vector2f point(pressed->position);
        for (auto& entry : entries_)
        {
            if (entry.button.isEnabled() && entry.button.contains(point) && entry.action)
            {
                entry.action();
                return;
            }
        }
    }
}

void MenuScreen::update(double)
{}

void MenuScreen::draw(sf::RenderTarget& target) const
{
    target.draw(title_);
    for (const auto& entry : entries_)
    {
        entry.button.draw(target);
    }
}