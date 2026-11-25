#pragma once

#include <memory>

#include "IGame.h"
#include "IRandomGenerator.h"

std::unique_ptr<IGame> createGame(std::shared_ptr<IRandomGenerator> randomGenerator = nullptr);
