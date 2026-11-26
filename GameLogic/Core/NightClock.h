#pragma once

#include <chrono>

class NightClock
{
public:
    void reset();
    int advance(double deltaSeconds);

    int getHour() const;
    bool isNightOver() const;

private:
    std::chrono::microseconds elapsed_{ 0 };
};
