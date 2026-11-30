#include "ButtonGroup.h"

#include <utility>

std::size_t ButtonGroup::add(Button button, std::function<void()> action)
{
    entries_.push_back({ std::move(button), std::move(action) });
    return entries_.size() - 1;
}

Button& ButtonGroup::at(std::size_t index)
{
    return entries_.at(index).button;
}

void ButtonGroup::handleEvent(const sf::Event& event)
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

void ButtonGroup::draw(sf::RenderTarget& target) const
{
    for (const auto& entry : entries_)
    {
        entry.button.draw(target);
    }
}

std::size_t ButtonGroup::size() const
{
    return entries_.size();
}