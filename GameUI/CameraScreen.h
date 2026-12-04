#pragma once

#include <functional>
#include <vector>

#include <SFML/Graphics.hpp>

#include "AnimatronicEnums.h"
#include "ButtonGroup.h"
#include "IScreen.h"

class CameraScreen : public IScreen
{
public:
    CameraScreen(const sf::Font& font, std::function<void(ECamera)> onSelectCamera, std::function<void()> onClose);
    void setSelectedCamera(ECamera camera);
    void setAnimatronics(const std::vector<EAnimatronicType>& animatronics);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::RectangleShape view_;
    sf::Text cameraName_;
    sf::Text animatronicsText_;
    ButtonGroup buttons_;

    sf::RectangleShape officeMarker_;
    sf::Text officeLabel_;
};