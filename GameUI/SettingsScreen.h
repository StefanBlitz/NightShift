#pragma once

#include <cstddef>
#include <functional>

#include "ButtonGroup.h"
#include "IScreen.h"

class SettingsScreen : public IScreen
{
public:
    SettingsScreen(const sf::Font& font, bool fullscreen,
        std::function<void(bool)> onFullscreenChanged, std::function<void()> onBack);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    void toggleFullscreen();

    sf::Text title_;
    ButtonGroup buttons_;
    std::size_t fullscreenIndex_ = 0;
    bool fullscreen_;
    std::function<void(bool)> onFullscreenChanged_;
};