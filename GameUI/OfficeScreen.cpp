#include "OfficeScreen.h"
#include "UiHelpers.h"

#include <utility>

namespace
{
    const sf::Vector2f doorwaySize(320.f, 660.f);
    const std::array<sf::Vector2f, 2> doorwayPositions = { sf::Vector2f(120.f, 240.f), sf::Vector2f(1480.f, 240.f) };
    constexpr float doorwayOutline = 4.f;

    const sf::Color doorwayFrameColor(160, 160, 160);
    const sf::Color darkDoorwayColor(25, 25, 30);
    const sf::Color closedDoorColor(110, 110, 120);
    const sf::Color litDoorwayColor(120, 110, 60);

    const sf::Vector2f sideButtonSize(150.f, 80.f);
    constexpr float buttonGap = 20.f;
    const sf::Vector2f monitorPosition(760.f, 930.f);
    const sf::Vector2f monitorSize(400.f, 80.f);

    constexpr unsigned visitorSize = 48;
    const sf::Color visitorColor(200, 30, 30);

    const sf::Vector2f screenSize(1920.f, 1080.f);
    const sf::Color darknessColor(0, 0, 0, 220);
}

OfficeScreen::OfficeScreen(const sf::Font& font, OfficeActions actions)
    : doorVisitors_{ sf::Text(font, "", visitorSize), sf::Text(font, "", visitorSize) }
{
    for (std::size_t i = 0; i < doors_.size(); ++i)
    {
        doors_[i].doorway.setPosition(doorwayPositions[i]);
        doors_[i].doorway.setSize(doorwaySize);
        doors_[i].doorway.setOutlineThickness(doorwayOutline);
        doors_[i].doorway.setOutlineColor(doorwayFrameColor);
        refreshDoor(doors_[i]);
        doorVisitors_[i].setFillColor(visitorColor);
    }

    for (ESide side : { ESide::Left, ESide::Right })
    {
        const sf::Vector2f doorButtonPosition =
            doorwayPositions[indexOf(side)] + sf::Vector2f(0.f, doorwaySize.y + buttonGap);
        const sf::Vector2f lightButtonPosition =
            doorButtonPosition + sf::Vector2f(sideButtonSize.x + buttonGap, 0.f);

        buttons_.add(Button(font, "Door", doorButtonPosition, sideButtonSize),
            [toggle = actions.toggleDoor, side] { if (toggle) toggle(side); });
        buttons_.add(Button(font, "Light", lightButtonPosition, sideButtonSize),
            [toggle = actions.toggleLight, side] { if (toggle) toggle(side); });
    }

    buttons_.add(Button(font, "Monitor", monitorPosition, monitorSize), std::move(actions.toggleMonitor));

    darkness_.setSize(screenSize);
    darkness_.setFillColor(darknessColor);
}

std::size_t OfficeScreen::indexOf(ESide side)
{
    return side == ESide::Left ? 0 : 1;
}

void OfficeScreen::refreshDoor(DoorView& door)
{
    if (door.closed)
    {
        door.doorway.setFillColor(closedDoorColor);
    }
    else
    {
        door.doorway.setFillColor(door.lightOn ? litDoorwayColor : darkDoorwayColor);
    }
}

void OfficeScreen::setDoor(ESide side, EDoorState state)
{
    DoorView& door = doors_[indexOf(side)];
    door.closed = state == EDoorState::Closed;
    refreshDoor(door);
}

void OfficeScreen::setLight(ESide side, ELightState state)
{
    DoorView& door = doors_[indexOf(side)];
    door.lightOn = state == ELightState::On;
    refreshDoor(door);
}

void OfficeScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void OfficeScreen::update(double)
{}

void OfficeScreen::draw(sf::RenderTarget& target) const
{
    for (const auto& door : doors_)
    {
        target.draw(door.doorway);
    }
    for (const auto& visitor : doorVisitors_)
    {
        target.draw(visitor);
    }
    buttons_.draw(target);

    if (powerOut_)
    {
        target.draw(darkness_);
    }
}

void OfficeScreen::setAnimatronicsAtDoor(ESide side, const std::vector<EAnimatronicType>& animatronics)
{
    const std::size_t index = indexOf(side);
    doorVisitors_[index].setString(animatronicNames(animatronics));
    centerText(doorVisitors_[index], doorwayPositions[index] + doorwaySize / 2.f);
}

void OfficeScreen::setPowerOut(bool powerOut)
{
    powerOut_ = powerOut;
}