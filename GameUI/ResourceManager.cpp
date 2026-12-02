#include "ResourceManager.h"

#include <utility>

ResourceManager::ResourceManager(std::filesystem::path assetsFolder)
    : assetsFolder_(std::move(assetsFolder))
{}

template <typename TResource>
const TResource& ResourceManager::getOrLoad(Cache<TResource>& cache, const std::string& subfolder, const std::string& fileName)
{
    auto found = cache.find(fileName);
    if (found == cache.end())
    {
        found = cache.try_emplace(fileName, assetsFolder_ / subfolder / fileName).first;
    }
    return found->second;
}

const sf::Font& ResourceManager::getFont(const std::string& fileName)
{
    return getOrLoad(fonts_, "fonts", fileName);
}

const sf::Texture& ResourceManager::getTexture(const std::string& fileName)
{
    return getOrLoad(textures_, "textures", fileName);
}

const sf::SoundBuffer& ResourceManager::getSoundBuffer(const std::string& fileName)
{
    return getOrLoad(soundBuffers_, "sfx", fileName);
}