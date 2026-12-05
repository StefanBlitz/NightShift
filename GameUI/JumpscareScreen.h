#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <vector>

#include <SFML/Graphics.hpp>

#include "AnimatronicEnums.h"
#include "IScreen.h"
#include "ResourceManager.h"

class JumpscareScreen : public IScreen
{
public:
    JumpscareScreen(ResourceManager& resources, std::function<void()> onNoiseStarted, std::function<void()> onFinished);

    void start(EAnimatronicType attacker);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    using Frames = std::vector<const sf::Texture*>;

    static std::array<Frames, 4> loadFrames(ResourceManager& resources);
    static Frames loadNoiseFrames(ResourceManager& resources);
    static void fitToScreen(sf::Sprite& sprite, const sf::Texture& texture);
    void showFrame(std::size_t index);

    std::array<Frames, 4> frames_; // same order as EAnimatronicType
    Frames noiseFrames_;
    sf::Sprite sprite_;
    sf::Sprite noiseSprite_;
    const Frames* currentFrames_ = nullptr;
    double elapsedSeconds_ = 0.0;
    bool showingNoise_ = false;
    bool finished_ = true;
    std::function<void()> onNoiseStarted_;
    std::function<void()> onFinished_;
};