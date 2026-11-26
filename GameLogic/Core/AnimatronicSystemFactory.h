#pragma once

#include <memory>

#include "../API/IRandomGenerator.h"
#include "IAnimatronicSystem.h"

std::unique_ptr<IAnimatronicSystem> createAnimatronicSystem(std::shared_ptr<IRandomGenerator> randomGenerator);
