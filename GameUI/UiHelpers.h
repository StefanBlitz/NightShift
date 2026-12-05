#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>

#include "AnimatronicEnums.h"
#include "GameEnums.h"

inline const sf::Vector2f screenSize(1920.f, 1080.f);

inline std::size_t sideIndex(ESide side)
{
    return side == ESide::Left ? 0 : 1;
}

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