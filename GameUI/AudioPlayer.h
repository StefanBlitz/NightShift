#pragma once

#include <filesystem>
#include <list>
#include <string>

#include <SFML/Audio/Music.hpp>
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

private:
    std::filesystem::path assetsFolder_;
    sf::Music music_;
    std::string currentMusic_;
    std::list<sf::Sound> sounds_;
};