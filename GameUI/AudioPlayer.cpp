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

    for (sf::Sound& sound : sounds_)
    {
        sound.setVolume(static_cast<float>(volumePercent_));
    }
}

int AudioPlayer::getVolume() const
{
    return volumePercent_;
}

void AudioPlayer::playSound(const sf::SoundBuffer& buffer)
{
    sounds_.remove_if([](const sf::Sound& sound)
        {
            return sound.getStatus() == sf::SoundSource::Status::Stopped;
        });

    sf::Sound& sound = sounds_.emplace_back(buffer);
    sound.setVolume(static_cast<float>(volumePercent_));
    sound.play();
}

void AudioPlayer::stopSounds()
{
    sounds_.clear();
}