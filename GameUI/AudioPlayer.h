#pragma once

#include <filesystem>
#include <string>

#include <SFML/Audio/Music.hpp>

#include <list>

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

class AudioPlayer
{
public:
    explicit AudioPlayer(std::filesystem::path assetsFolder);

    void playMusic(const std::string& fileName);
    void stopMusic();

    void playSound(const sf::SoundBuffer& buffer);
    void stopSounds();

    void setVolume(int percent);
    int getVolume() const;

private:
    std::filesystem::path assetsFolder_;
    sf::Music music_;

    std::list<sf::Sound> sounds_;
    std::string currentMusic_;
    int volumePercent_ = 70;
};