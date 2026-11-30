#include "OfficeScreen.h"
#include <utility>
#include <string>

namespace
{
    constexpr unsigned hourSize = 72;
    constexpr unsigned infoSize = 48;
    const sf::Vector2f hourPosition(60.f, 30.f);
    const sf::Vector2f nightPosition(60.f, 110.f);
    const sf::Vector2f powerPosition(1540.f, 30.f);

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
}

OfficeScreen::OfficeScreen(const sf::Font& font, OfficeActions actions)
    : hourText_(font, "", hourSize)
    , nightText_(font, "", infoSize)
    , powerText_(font, "", infoSize)
{
    hourText_.setPosition(hourPosition);
    nightText_.setPosition(nightPosition);
    powerText_.setPosition(powerPosition);

    for (std::size_t i = 0; i < doors_.size(); ++i)
    {
        doors_[i].doorway.setPosition(doorwayPositions[i]);
        doors_[i].doorway.setSize(doorwaySize);
        doors_[i].doorway.setOutlineThickness(doorwayOutline);
        doors_[i].doorway.setOutlineColor(doorwayFrameColor);
        refreshDoor(doors_[i]);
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

    setHour(0);
    setNight(1);
    setPower(100);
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

void OfficeScreen::setHour(int hour)
{
    const int displayHour = hour == 0 ? 12 : hour;
    hourText_.setString(std::to_string(displayHour) + " AM");
}

void OfficeScreen::setNight(int night)
{
    nightText_.setString("Night " + std::to_string(night));
}

void OfficeScreen::setPower(int percent)
{
    powerText_.setString("Power: " + std::to_string(percent) + "%");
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
    buttons_.draw(target);
    target.draw(hourText_);
    target.draw(nightText_);
    target.draw(powerText_);
}