#include "JumpscareScreen.h"

#include <utility>

#include "UiHelpers.h"

namespace
{
    constexpr double durationSeconds = 2.0;
    constexpr double flashIntervalSeconds = 0.1;
    constexpr unsigned nameSize = 200;
    const sf::Vector2f screenSize(1920.f, 1080.f);
    const sf::Vector2f nameCenter(960.f, 540.f);
    const sf::Color brightRed(200, 0, 0);
    const sf::Color darkRed(90, 0, 0);

    const char* animatronicName(EAnimatronicType type)
    {
        switch (type)
        {
        case EAnimatronicType::Frank:  return "FRANK";
        case EAnimatronicType::Bart:   return "BART";
        case EAnimatronicType::Chiki:  return "CHIKI";
        case EAnimatronicType::Ferret: return "FERRET";
        }
        return "?";
    }
}

JumpscareScreen::JumpscareScreen(const sf::Font& font, std::function<void()> onFinished)
    : attackerName_(font, "", nameSize)
    , onFinished_(std::move(onFinished))
{
    background_.setSize(screenSize);
    background_.setFillColor(brightRed);
}

void JumpscareScreen::start(EAnimatronicType attacker)
{
    attackerName_.setString(animatronicName(attacker));
    centerText(attackerName_, nameCenter);
    elapsedSeconds_ = 0.0;
    finished_ = false;
}

void JumpscareScreen::handleEvent(const sf::Event&)
{}

void JumpscareScreen::update(double deltaSeconds)
{
    if (finished_)
    {
        return;
    }

    elapsedSeconds_ += deltaSeconds;
    const bool brightFrame = static_cast<int>(elapsedSeconds_ / flashIntervalSeconds) % 2 == 0;
    background_.setFillColor(brightFrame ? brightRed : darkRed);

    if (elapsedSeconds_ >= durationSeconds)
    {
        finished_ = true;
        if (onFinished_)
        {
            onFinished_();
        }
    }
}

void JumpscareScreen::draw(sf::RenderTarget& target) const
{
    target.draw(background_);
    target.draw(attackerName_);
}