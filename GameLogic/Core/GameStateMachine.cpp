#include "GameStateMachine.h"

namespace nightshift {

EGameState GameStateMachine::getState() const {
    return m_state;
}

bool GameStateMachine::isPlaying() const {
    return m_state == EGameState::Playing;
}

bool GameStateMachine::canTransition(EGameState from, EGameState to) {
    switch (from) {
    case EGameState::MainMenu:
        return to == EGameState::Playing;
    case EGameState::Playing:
        return to == EGameState::Paused || to == EGameState::GameOver ||
               to == EGameState::NightWon;
    case EGameState::Paused:
        return to == EGameState::Playing || to == EGameState::MainMenu;
    case EGameState::GameOver:
    case EGameState::NightWon:
        return to == EGameState::MainMenu || to == EGameState::Playing;
    }
    return false;
}

bool GameStateMachine::transitionTo(EGameState newState) {
    if (!canTransition(m_state, newState)) {
        return false;
    }
    m_state = newState;
    return true;
}

} // namespace nightshift
