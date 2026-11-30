#pragma once

#include <filesystem>
#include <string>

#include <SFML/Audio/Music.hpp>

class AudioPlayer
{
public:
    explicit AudioPlayer(std::filesystem::path assetsFolder);

    void playMusic(const std::string& fileName);
    void stopMusic();

    void setVolume(int percent);
    int getVolume() const;

private:
    std::filesystem::path assetsFolder_;
    sf::Music music_;
    std::string currentMusic_;
    int volumePercent_ = 70;
};