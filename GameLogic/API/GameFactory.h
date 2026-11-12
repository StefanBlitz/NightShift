#pragma once

#include <memory>

#include "IGame.h"
#include "IRandomGenerator.h"
#include "ITimeSource.h"

namespace nightshift {

// Singura funcție prin care exteriorul obține un joc.
// Implementarea este în Core/GameFactory.cpp.
std::unique_ptr<IGame> createGame(std::shared_ptr<ITimeSource> timeSource,
                                  std::shared_ptr<IRandomGenerator> randomGenerator);

} // namespace nightshift
