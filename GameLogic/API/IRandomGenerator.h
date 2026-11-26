#pragma once

class IRandomGenerator
{
public:
    virtual ~IRandomGenerator() = default;

    virtual int nextInt(int minimum, int maximum) = 0;
};
