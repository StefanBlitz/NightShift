#pragma once

#include <filesystem>
#include <map>
#include <string>

#include <SFML/Graphics/Font.hpp>

class ResourceManager
{
public:
    explicit ResourceManager(std::filesystem::path assetsFolder);

    const sf::Font& getFont(const std::string& fileName);

private:
    std::filesystem::path assetsFolder_;
    std::map<std::string, sf::Font> fonts_;
};