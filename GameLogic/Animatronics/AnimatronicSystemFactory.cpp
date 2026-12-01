#include "pch.h"
#include "../Core/AnimatronicSystemFactory.h"

#include <utility>

#include "AnimatronicSystem.h"

std::unique_ptr<IAnimatronicSystem> createAnimatronicSystem(std::shared_ptr<IRandomGenerator> randomGenerator)
{
    return std::make_unique<AnimatronicSystem>(std::move(randomGenerator));
}