#include "CameraScreen.h"
#include "UiHelpers.h"

#include <array>
#include <string>
#include <utility>

namespace
{
    const sf::Vector2f viewPosition(60.f, 200.f);
    const sf::Vector2f viewSize(1200.f, 720.f);
    constexpr float viewOutline = 4.f;
    const sf::Color viewColor(20, 28, 20);
    const sf::Color viewFrameColor(160, 160, 160);

    constexpr unsigned nameSize = 56;
    const sf::Vector2f namePosition(90.f, 220.f);

    constexpr int cameraCount = 8;
    const sf::Vector2f mapButtonSize(160.f, 70.f);

    const std::array<sf::Vector2f, cameraCount> mapButtonPositions = {
        sf::Vector2f(1510.f, 180.f), // Stage
        sf::Vector2f(1510.f, 300.f), // DiningArea
        sf::Vector2f(1330.f, 420.f), // Backstage
        sf::Vector2f(1330.f, 540.f), // SupplyCloset
        sf::Vector2f(1690.f, 540.f), // Kitchen
        sf::Vector2f(1690.f, 420.f), // Restrooms
        sf::Vector2f(1330.f, 660.f), // LeftHall
        sf::Vector2f(1690.f, 660.f), // RightHall
    };

    const char* cameraTitle(ECamera camera)
    {
        switch (camera)
        {
        case ECamera::Stage:        return "Stage";
        case ECamera::DiningArea:   return "Dining Area";
        case ECamera::Backstage:    return "Backstage";
        case ECamera::SupplyCloset: return "Supply Closet";
        case ECamera::Kitchen:      return "Kitchen";
        case ECamera::Restrooms:    return "Restrooms";
        case ECamera::LeftHall:     return "Left Hall";
        case ECamera::RightHall:    return "Right Hall";
        }
        return "?";
    }

    std::string cameraShortLabel(ECamera camera)
    {
        return "CAM " + std::to_string(static_cast<int>(camera) + 1);
    }

    std::string cameraLabel(ECamera camera)
    {
        return cameraShortLabel(camera) + " - " + cameraTitle(camera);
    }

    const sf::Vector2f closePosition(460.f, 950.f);
    const sf::Vector2f closeSize(400.f, 80.f);

    constexpr unsigned animatronicsSize = 96;
    const sf::Vector2f animatronicsCenter(660.f, 560.f);
    const sf::Color animatronicsColor(200, 30, 30);
    const sf::Vector2f officePosition(1510.f, 780.f);
    const sf::Color officeColor(40, 70, 40);
    const sf::Color officeFrameColor(120, 200, 120);
    constexpr unsigned officeLabelSize = 40;
}

CameraScreen::CameraScreen(const sf::Font& font, std::function<void(ECamera)> onSelectCamera, std::function<void()> onClose)
    : cameraName_(font, "", nameSize)
    , animatronicsText_(font, "", animatronicsSize)
    , officeLabel_(font, "YOU", officeLabelSize)
{
    view_.setPosition(viewPosition);
    view_.setSize(viewSize);
    view_.setFillColor(viewColor);
    view_.setOutlineThickness(viewOutline);
    view_.setOutlineColor(viewFrameColor);


    cameraName_.setPosition(namePosition);

    animatronicsText_.setFillColor(animatronicsColor);

    for (int i = 0; i < cameraCount; ++i)
    {
        const ECamera camera = static_cast<ECamera>(i);
        buttons_.add(Button(font, cameraShortLabel(camera), mapButtonPositions[i], mapButtonSize),
            [select = onSelectCamera, camera] { if (select) select(camera); });
    }

    buttons_.add(Button(font, "Close", closePosition, closeSize), std::move(onClose));

    setSelectedCamera(ECamera::Stage);
    officeMarker_.setPosition(officePosition);
    officeMarker_.setSize(mapButtonSize);
    officeMarker_.setFillColor(officeColor);
    officeMarker_.setOutlineThickness(2.f);
    officeMarker_.setOutlineColor(officeFrameColor);

    centerText(officeLabel_, officePosition + mapButtonSize / 2.f);
}

void CameraScreen::setSelectedCamera(ECamera camera)
{
    cameraName_.setString(cameraLabel(camera));
}

void CameraScreen::handleEvent(const sf::Event& event)
{
    buttons_.handleEvent(event);
}

void CameraScreen::update(double)
{}

void CameraScreen::draw(sf::RenderTarget& target) const
{
    target.draw(view_);
    target.draw(cameraName_);
    target.draw(animatronicsText_);
    buttons_.draw(target);
    target.draw(officeMarker_);
    target.draw(officeLabel_);
}

void CameraScreen::setAnimatronics(const std::vector<EAnimatronicType>& animatronics)
{
    animatronicsText_.setString(animatronicNames(animatronics));
    centerText(animatronicsText_, animatronicsCenter);
}