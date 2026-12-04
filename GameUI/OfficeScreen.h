#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <vector>
#include <optional>

#include <SFML/Graphics.hpp>

#include "ButtonGroup.h"
#include "GameEnums.h"
#include "IScreen.h"
#include "AnimatronicEnums.h"

struct OfficeBackground
{
    const sf::Texture& normal;
    const sf::Texture& leftLight;
    const sf::Texture& rightLight;
    const sf::Texture& leftDoor;
    const sf::Texture& rightDoor;
    const sf::Texture& powerOut;
    const sf::Texture& frankAtDoor;
    const sf::Texture& bartAtDoor;
    const sf::Texture& chikiAtDoor;
    const sf::Texture& ferretAtDoor;
};


struct OfficeActions
{
    std::function<void(ESide)> toggleDoor;
    std::function<void(ESide)> toggleLight;
    std::function<void()> toggleMonitor;
};

class OfficeScreen : public IScreen
{
public:
    OfficeScreen(const sf::Font& font, const OfficeBackground& background, OfficeActions actions);

    void setDoor(ESide side, EDoorState state);
    void setLight(ESide side, ELightState state);
    void setAnimatronicsAtDoor(ESide side, const std::vector<EAnimatronicType>& animatronics);
    void setPowerOut(bool powerOut);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    struct DoorView
    {
        sf::RectangleShape doorway;
        bool closed = false;
        bool lightOn = false;
        std::optional<EAnimatronicType> visitor;
    };

    static std::size_t indexOf(ESide side);
    static void refreshDoor(DoorView& door);

    void refreshBackground();
    const sf::Texture& sideTexture(std::size_t index, const sf::Texture& litTexture) const;

    const sf::Texture* normalTexture_;
    const sf::Texture* leftLightTexture_;
    const sf::Texture* rightLightTexture_;
    const sf::Texture* powerOutTexture_;
    std::array<const sf::Texture*, 4> visitorTextures_; 
    

    sf::Sprite leftHalf_;
    sf::Sprite rightHalf_;
    sf::Sprite leftDoor_;
    sf::Sprite rightDoor_;

    std::array<DoorView, 2> doors_;
    
    ButtonGroup buttons_;

    bool powerOut_ = false;

};