#include "GameStateMachine.h"

namespace nightshift {

GameState GameStateMachine::getState() const {
    return m_state;
}

bool GameStateMachine::isPlaying() const {
    return m_state == GameState::Playing;
}

bool GameStateMachine::canTransition(GameState from, GameState to) {
    switch (from) {
    case GameState::MainMenu:
        return to == GameState::Playing;
    case GameState::Playing:
        return to == GameState::Paused || to == GameState::GameOver ||
               to == GameState::NightWon;
    case GameState::Paused:
        return to == GameState::Playing || to == GameState::MainMenu;
    case GameState::GameOver:
    case GameState::NightWon:
        return to == GameState::MainMenu || to == GameState::Playing;
    }
    return false;
}

bool GameStateMachine::transitionTo(GameState newState) {
    if (!canTransition(m_state, newState)) {
        return false;
    }
    m_state = newState;
    return true;
}

} // namespace nightshift
