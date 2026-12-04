#include "ButtonGroup.h"

#include <utility>

std::size_t ButtonGroup::add(Button button, std::function<void()> action, std::function<void()> releaseAction)
{
    entries_.push_back({ std::move(button), std::move(action), std::move(releaseAction) });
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
        for (std::size_t i = 0; i < entries_.size(); ++i)
        {
            Entry& entry = entries_[i];
            if (entry.button.isEnabled() && entry.button.contains(point))
            {
                pressedIndex_ = i;
                if (entry.action)
                {
                    entry.action();
                }
                return;
            }
        }
    }
    else if (const auto* released = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (released->button != sf::Mouse::Button::Left || !pressedIndex_)
        {
            return;
        }

        const std::size_t index = *pressedIndex_;
        pressedIndex_.reset();
        if (entries_[index].releaseAction)
        {
            entries_[index].releaseAction();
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