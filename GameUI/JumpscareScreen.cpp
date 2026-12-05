#include "JumpscareScreen.h"

#include <string>
#include <utility>

namespace
{
    constexpr double framesPerSecond = 12.0;
    const sf::Vector2f screenSize(1920.f, 1080.f);

    struct FrameSet
    {
        const char* prefix;
        int count;
    };

    FrameSet frameSet(EAnimatronicType type)
    {
        switch (type)
        {
        case EAnimatronicType::Frank:  return { "frank", 13 };
        case EAnimatronicType::Bart:   return { "bart", 11 };
        case EAnimatronicType::Chiki:  return { "chiki", 13 };
        case EAnimatronicType::Ferret: return { "ferret", 13 };
        }
        return { "frank", 13 };
    }
}

std::array<JumpscareScreen::Frames, 4> JumpscareScreen::loadFrames(ResourceManager& resources)
{
    std::array<Frames, 4> frames;
    for (std::size_t type = 0; type < frames.size(); ++type)
    {
        const FrameSet set = frameSet(static_cast<EAnimatronicType>(type));
        for (int i = 0; i < set.count; ++i)
        {
            const std::string fileName = "jumpscare/" + std::string(set.prefix) + "_" + std::to_string(i) + ".png";
            frames[type].push_back(&resources.getTexture(fileName));
        }
    }
    return frames;
}

JumpscareScreen::JumpscareScreen(ResourceManager& resources, std::function<void()> onFinished)
    : frames_(loadFrames(resources))
    , sprite_(*frames_[0][0])
    , onFinished_(std::move(onFinished))
{
    const sf::Vector2f textureSize(frames_[0][0]->getSize());
    const float scale = screenSize.y / textureSize.y;
    sprite_.setScale({ scale, scale });
    sprite_.setPosition({ (screenSize.x - textureSize.x * scale) / 2.f, 0.f });
}

void JumpscareScreen::start(EAnimatronicType attacker)
{
    currentFrames_ = &frames_[static_cast<std::size_t>(attacker)];
    elapsedSeconds_ = 0.0;
    finished_ = false;
    showFrame(0);
}

void JumpscareScreen::showFrame(std::size_t index)
{
    sprite_.setTexture(*(*currentFrames_)[index]);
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
    const double durationSeconds = currentFrames_->size() / framesPerSecond;
    if (elapsedSeconds_ >= durationSeconds)
    {
        finished_ = true;
        if (onFinished_)
        {
            onFinished_();
        }
        return;
    }

    showFrame(static_cast<std::size_t>(elapsedSeconds_ * framesPerSecond));
}

void JumpscareScreen::draw(sf::RenderTarget& target) const
{
    target.draw(sprite_);
}