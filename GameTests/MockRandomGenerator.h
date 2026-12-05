#pragma once

#include <gmock/gmock.h>
#include "IRandomGenerator.h"

class MockRandomGenerator : public IRandomGenerator
{
public:
    MOCK_METHOD(int, nextInt, (int minimum, int maximum), (override));
};