#pragma once

#include <SFML/Graphics/Text.hpp>

#include <string>
#include <vector>

#include "AnimatronicEnums.h"

inline void centerText(sf::Text& text, sf::Vector2f center)
{
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.f);
    text.setPosition(center);
}

inline const char* animatronicName(EAnimatronicType type)
{
    switch (type)
    {
    case EAnimatronicType::Frank:  return "FRANK";
    case EAnimatronicType::Bart:   return "BART";
    case EAnimatronicType::Chiki:  return "CHIKI";
    case EAnimatronicType::Ferret: return "FERRET";
    }
    return "?";
}

inline std::string animatronicNames(const std::vector<EAnimatronicType>& animatronics)
{
    std::string names;
    for (EAnimatronicType type : animatronics)
    {
        if (!names.empty())
        {
            names += "  ";
        }
        names += animatronicName(type);
    }
    return names;
}