#include "OfficeScreen.h"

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

    const sf::Vector2f screenSize(1920.f, 1080.f);

    constexpr float leftDoorTextureX = 55.f;
    constexpr float rightDoorTextureX = 1285.f;
}

OfficeScreen::OfficeScreen(const sf::Font& font, const OfficeBackground& background, OfficeActions actions)
    : normalTexture_(&background.normal)
    , leftLightTexture_(&background.leftLight)
    , rightLightTexture_(&background.rightLight)
    , powerOutTexture_(&background.powerOut)
    , visitorTextures_{ &background.frankAtDoor, &background.bartAtDoor,
                        &background.chikiAtDoor, &background.ferretAtDoor }
    , leftHalf_(background.normal)
    , rightHalf_(background.normal)
    , leftDoor_(background.leftDoor)
    , rightDoor_(background.rightDoor) 
{
    const sf::Vector2i textureSize(background.normal.getSize());
    const int halfWidth = textureSize.x / 2;
    leftHalf_.setTextureRect(sf::IntRect({ 0, 0 }, { halfWidth, textureSize.y }));
    rightHalf_.setTextureRect(sf::IntRect({ halfWidth, 0 }, { textureSize.x - halfWidth, textureSize.y }));

    const float scale = screenSize.y / static_cast<float>(textureSize.y);
    const float left = (screenSize.x - static_cast<float>(textureSize.x) * scale) / 2.f;
    leftHalf_.setScale({ scale, scale });
    rightHalf_.setScale({ scale, scale });
    leftHalf_.setPosition({ left, 0.f });
    rightHalf_.setPosition({ left + static_cast<float>(halfWidth) * scale, 0.f });

    leftDoor_.setScale({ scale, scale });
    rightDoor_.setScale({ scale, scale });
    leftDoor_.setPosition({ left + leftDoorTextureX * scale, 0.f });
    rightDoor_.setPosition({ left + rightDoorTextureX * scale, 0.f });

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
            [this, toggle = actions.toggleLight, side]
            {
                if (toggle && !doors_[indexOf(side)].lightOn) toggle(side);
            },
            [this, toggle = actions.toggleLight, side]
            {
                if (toggle && doors_[indexOf(side)].lightOn) toggle(side);
            });
    }

    buttons_.add(Button(font, "Monitor", monitorPosition, monitorSize), std::move(actions.toggleMonitor));
}

std::size_t OfficeScreen::indexOf(ESide side)
{
    return side == ESide::Left ? 0 : 1;
}

void OfficeScreen::refreshBackground()
{
    if (powerOut_)
    {
        leftHalf_.setTexture(*powerOutTexture_);
        rightHalf_.setTexture(*powerOutTexture_);
        return;
    }
    leftHalf_.setTexture(sideTexture(0, *leftLightTexture_));
    rightHalf_.setTexture(sideTexture(1, *rightLightTexture_));
}

const sf::Texture& OfficeScreen::sideTexture(std::size_t index, const sf::Texture& litTexture) const
{
    const DoorView& door = doors_[index];
    if (!door.lightOn)
    {
        return *normalTexture_;
    }
    if (door.visitor)
    {
        return *visitorTextures_[static_cast<std::size_t>(*door.visitor)];
    }
    return litTexture;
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
    refreshBackground();
}

void OfficeScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void OfficeScreen::update(double)
{}

void OfficeScreen::draw(sf::RenderTarget& target) const
{
    target.draw(leftHalf_);
    target.draw(rightHalf_);

    if (doors_[0].closed)
    {
        target.draw(leftDoor_);
    }
    if (doors_[1].closed)
    {
        target.draw(rightDoor_);
    }
    buttons_.draw(target);
}

void OfficeScreen::setAnimatronicsAtDoor(ESide side, const std::vector<EAnimatronicType>& animatronics)
{
    const std::size_t index = indexOf(side);
    doors_[index].visitor = animatronics.empty() ? std::nullopt : std::optional(animatronics.front());
    refreshBackground();
}

void OfficeScreen::setPowerOut(bool powerOut)
{
    powerOut_ = powerOut;
    refreshBackground();
}