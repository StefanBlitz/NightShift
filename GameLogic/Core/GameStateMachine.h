#pragma once

#include "../API/GameEnums.h"

class GameStateMachine
{
public:
    EGameState getState() const;
    bool canTransitionTo(EGameState nextState) const;
    bool transitionTo(EGameState nextState);

private:
    EGameState state_ = EGameState::MainMenu;
};
