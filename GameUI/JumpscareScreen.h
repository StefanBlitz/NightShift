#pragma once

#include <functional>

#include <SFML/Graphics.hpp>

#include "AnimatronicEnums.h"
#include "IScreen.h"

class JumpscareScreen : public IScreen
{
public:
    JumpscareScreen(const sf::Font& font, std::function<void()> onFinished);

    void start(EAnimatronicType attacker);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::RectangleShape background_;
    sf::Text attackerName_;
    double elapsedSeconds_ = 0.0;
    bool finished_ = true;
    std::function<void()> onFinished_;
};