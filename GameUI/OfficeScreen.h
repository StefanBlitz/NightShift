#pragma once

#include <array>
#include <cstddef>
#include <functional>

#include <SFML/Graphics.hpp>

#include "ButtonGroup.h"
#include "GameEnums.h"
#include "IScreen.h"

struct OfficeActions
{
    std::function<void(ESide)> toggleDoor;
    std::function<void(ESide)> toggleLight;
    std::function<void()> toggleMonitor;
};

class OfficeScreen : public IScreen
{
public:
    OfficeScreen(const sf::Font& font, OfficeActions actions);

    void setDoor(ESide side, EDoorState state);
    void setLight(ESide side, ELightState state);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    struct DoorView
    {
        sf::RectangleShape doorway;
        bool closed = false;
        bool lightOn = false;
    };

    static std::size_t indexOf(ESide side);
    static void refreshDoor(DoorView& door);

    std::array<DoorView, 2> doors_;
    ButtonGroup buttons_;
};