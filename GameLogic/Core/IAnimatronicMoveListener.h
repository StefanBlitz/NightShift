#pragma once

#include "../API/AnimatronicEnums.h"

class IAnimatronicMoveListener
{
public:
    virtual ~IAnimatronicMoveListener() = default;

    virtual void onAnimatronicMoved(EAnimatronicType type, ERoom from, ERoom to) = 0;
};
