#include "pch.h"
#include "../API/GameFactory.h"

#include <utility>

#include "AnimatronicSystemFactory.h"
#include "Game.h"
#include "StandardRandomGenerator.h"

std::unique_ptr<IGame> createGame(std::shared_ptr<IRandomGenerator> randomGenerator)
{
    if (!randomGenerator)
    {
        randomGenerator = std::make_shared<StandardRandomGenerator>();
    }
    return std::make_unique<Game>(createAnimatronicSystem(std::move(randomGenerator)));
}
