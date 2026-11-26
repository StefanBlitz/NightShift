#include "pch.h"
#include "GameStateMachine.h"

EGameState GameStateMachine::getState() const
{
    return state_;
}

bool GameStateMachine::canTransitionTo(EGameState nextState) const
{
    switch (state_)
    {
    case EGameState::MainMenu:
        return nextState == EGameState::Playing;
    case EGameState::Playing:
        return nextState == EGameState::Paused
            || nextState == EGameState::NightWon
            || nextState == EGameState::GameWon
            || nextState == EGameState::GameOver;
    case EGameState::Paused:
    case EGameState::NightWon:
    case EGameState::GameWon:
    case EGameState::GameOver:
        return nextState == EGameState::Playing
            || nextState == EGameState::MainMenu;
    }
    return false;
}

bool GameStateMachine::transitionTo(EGameState nextState)
{
    if (!canTransitionTo(nextState))
    {
        return false;
    }
    state_ = nextState;
    return true;
}
