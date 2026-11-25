#include "pch.h"
#include "StandardRandomGenerator.h"

int StandardRandomGenerator::nextInt(int minimum, int maximum)
{
    return std::uniform_int_distribution<int>(minimum, maximum)(engine_);
}
