#pragma once

#include <filesystem>
#include <map>
#include <string>

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

class ResourceManager
{
public:
    explicit ResourceManager(std::filesystem::path assetsFolder);

    const sf::Font& getFont(const std::string& fileName);
    const sf::Texture& getTexture(const std::string& fileName);
    const sf::SoundBuffer& getSoundBuffer(const std::string& fileName);

private:
    template <typename TResource>
    using Cache = std::map<std::string, TResource>;

    template <typename TResource>
    const TResource& getOrLoad(Cache<TResource>& cache, const std::string& subfolder, const std::string& fileName);

    std::filesystem::path assetsFolder_;
    Cache<sf::Font> fonts_;
    Cache<sf::Texture> textures_;
    Cache<sf::SoundBuffer> soundBuffers_;
};