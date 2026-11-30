#include "MessageScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr unsigned titleSize = 120;
    constexpr unsigned subtitleSize = 56;
    const sf::Vector2f titleCenter(960.f, 320.f);
    const sf::Vector2f subtitleCenter(960.f, 450.f);

    constexpr float firstButtonY = 600.f;
    constexpr float buttonSpacing = 30.f;
    const sf::Vector2f buttonSize(480.f, 90.f);
}

MessageScreen::MessageScreen(const sf::Font& font, const std::string& title, const std::string& subtitle,
    std::vector<MessageButton> buttons)
    : title_(font, title, titleSize)
    , subtitle_(font, "", subtitleSize)
{
    centerText(title_, titleCenter);
    setSubtitle(subtitle);

    for (auto& button : buttons)
    {
        const float y = firstButtonY + static_cast<float>(buttons_.size()) * (buttonSize.y + buttonSpacing);
        const sf::Vector2f position(titleCenter.x - buttonSize.x / 2.f, y);
        buttons_.add(Button(font, button.label, position, buttonSize), std::move(button.action));
    }
}

void MessageScreen::setSubtitle(const std::string& subtitle)
{
    subtitle_.setString(subtitle);
    centerText(subtitle_, subtitleCenter);
}

void MessageScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void MessageScreen::update(double)
{}

void MessageScreen::draw(sf::RenderTarget& target) const
{
    target.draw(title_);
    target.draw(subtitle_);
    buttons_.draw(target);
}