#include "JumpscareScreen.h"

#include <string>
#include <utility>

namespace
{
    constexpr double framesPerSecond = 12.0;
    constexpr int noiseFrameCount = 8;
    constexpr double noiseFramesPerSecond = 24.0;
    constexpr double noiseDurationSeconds = 1.5;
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

JumpscareScreen::Frames JumpscareScreen::loadNoiseFrames(ResourceManager& resources)
{
    Frames frames;
    for (int i = 0; i < noiseFrameCount; ++i)
    {
        frames.push_back(&resources.getTexture("noise/noise_" + std::to_string(i) + ".png"));
    }
    return frames;
}

void JumpscareScreen::fitToScreen(sf::Sprite& sprite, const sf::Texture& texture)
{
    const sf::Vector2f textureSize(texture.getSize());
    const float scale = screenSize.y / textureSize.y;
    sprite.setScale({ scale, scale });
    sprite.setPosition({ (screenSize.x - textureSize.x * scale) / 2.f, 0.f });
}

JumpscareScreen::JumpscareScreen(ResourceManager& resources, std::function<void()> onNoiseStarted, std::function<void()> onFinished)
    : frames_(loadFrames(resources))
    , noiseFrames_(loadNoiseFrames(resources))
    , sprite_(*frames_[0][0])
    , noiseSprite_(*noiseFrames_[0])
    , onNoiseStarted_(std::move(onNoiseStarted))
    , onFinished_(std::move(onFinished))
{
    fitToScreen(sprite_, *frames_[0][0]);
    fitToScreen(noiseSprite_, *noiseFrames_[0]);
}

void JumpscareScreen::start(EAnimatronicType attacker)
{
    currentFrames_ = &frames_[static_cast<std::size_t>(attacker)];
    elapsedSeconds_ = 0.0;
    showingNoise_ = false;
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

    const double jumpscareSeconds = currentFrames_->size() / framesPerSecond;
    if (elapsedSeconds_ < jumpscareSeconds)
    {
        showFrame(static_cast<std::size_t>(elapsedSeconds_ * framesPerSecond));
        return;
    }

    const double noiseSeconds = elapsedSeconds_ - jumpscareSeconds;
    if (noiseSeconds < noiseDurationSeconds)
    {
        if (!showingNoise_)
        {
            showingNoise_ = true;
            if (onNoiseStarted_)
            {
                onNoiseStarted_();
            }
        }
        const std::size_t noiseFrame = static_cast<std::size_t>(noiseSeconds * noiseFramesPerSecond) % noiseFrames_.size();
        noiseSprite_.setTexture(*noiseFrames_[noiseFrame]);
        return;
    }

    finished_ = true;
    if (onFinished_)
    {
        onFinished_();
    }
}

void JumpscareScreen::draw(sf::RenderTarget& target) const
{
    target.draw(showingNoise_ ? noiseSprite_ : sprite_);
}