#pragma once

#include <functional>

#include "Button.h"
#include "IScreen.h"

class SettingsScreen : public IScreen
{
public:
    SettingsScreen(const sf::Font& font, std::function<void()> onBack);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::Text title_;
    Button backButton_;
    std::function<void()> onBack_;
};