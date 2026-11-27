#pragma once

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

class IScreen
{
public:
    virtual ~IScreen() = default;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(double deltaSeconds) = 0;
    virtual void draw(sf::RenderTarget& target) const = 0;
};