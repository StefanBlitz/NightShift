#include "AudioPlayer.h"

#include <utility>

#include <SFML/System/Exception.hpp>

AudioPlayer::AudioPlayer(std::filesystem::path assetsFolder)
    : assetsFolder_(std::move(assetsFolder))
{}

void AudioPlayer::playMusic(const std::string& fileName)
{
    const bool alreadyPlaying =
        currentMusic_ == fileName && music_.getStatus() == sf::SoundSource::Status::Playing;
    if (alreadyPlaying)
    {
        return;
    }

    if (!music_.openFromFile(assetsFolder_ / "music" / fileName))
    {
        throw sf::Exception("Cannot open music: " + fileName);
    }

    music_.setLooping(true);
    music_.setVolume(static_cast<float>(volumePercent_));
    music_.play();
    currentMusic_ = fileName;
}

void AudioPlayer::stopMusic()
{
    music_.stop();
    currentMusic_.clear();
}

void AudioPlayer::setVolume(int percent)
{
    volumePercent_ = percent;
    music_.setVolume(static_cast<float>(volumePercent_));
}

int AudioPlayer::getVolume() const
{
    return volumePercent_;
}