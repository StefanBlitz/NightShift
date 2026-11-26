#pragma once

#include <random>

#include "../API/IRandomGenerator.h"

class StandardRandomGenerator final : public IRandomGenerator
{
public:
    int nextInt(int minimum, int maximum) override;

private:
    std::mt19937 engine_{ std::random_device{}() };
};
