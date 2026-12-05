#pragma once

#include <cstddef>
#include <functional>
#include <optional>
#include <vector>

#include "Button.h"

class ButtonGroup
{
public:
    std::size_t add(Button button, std::function<void()> action, std::function<void()> releaseAction = nullptr);
    Button& at(std::size_t index);
    std::size_t size() const;

    void handleEvent(const sf::Event& event);
    void draw(sf::RenderTarget& target) const;

private:
    struct Entry
    {
        Button button;
        std::function<void()> action;
        std::function<void()> releaseAction;
    };

    std::vector<Entry> entries_;
    std::optional<std::size_t> pressedIndex_;
};