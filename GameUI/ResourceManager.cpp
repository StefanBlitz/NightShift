#include "ResourceManager.h"

#include <utility>

ResourceManager::ResourceManager(std::filesystem::path assetsFolder)
    : assetsFolder_(std::move(assetsFolder))
{

}

const sf::Font& ResourceManager::getFont(const std::string& fileName)
{
    auto found = fonts_.find(fileName);
    if (found == fonts_.end())
    {
        found = fonts_.try_emplace(fileName, assetsFolder_ / "fonts" / fileName).first;
    }
    return found->second;
}