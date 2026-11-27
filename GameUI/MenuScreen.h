#pragma once

#include <functional>
#include <string>
#include <vector>

#include "Button.h"
#include "IScreen.h"

struct MenuActions
{
    std::function<void()> newNight;
    std::function<void()> continueNight;
    std::function<void()> settings;
    std::function<void()> exit;
};

class MenuScreen : public IScreen
{
public:
    MenuScreen(const sf::Font& font, MenuActions actions);

    void setContinueEnabled(bool enabled);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    struct MenuEntry
    {
        Button button;
        std::function<void()> action;
    };

    void addEntry(const sf::Font& font, const std::string& label, std::function<void()> action);

    sf::Text title_;
    std::vector<MenuEntry> entries_;
};