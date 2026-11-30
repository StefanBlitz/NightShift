#pragma once

#include <cstddef>
#include <functional>
#include <vector>

#include "Button.h"

class ButtonGroup
{
public:
    std::size_t add(Button button, std::function<void()> action);
    Button& at(std::size_t index);

    void handleEvent(const sf::Event& event);
    void draw(sf::RenderTarget& target) const;
    std::size_t size() const;

private:
    struct Entry
    {
        Button button;
        std::function<void()> action;
    };

    std::vector<Entry> entries_;
};