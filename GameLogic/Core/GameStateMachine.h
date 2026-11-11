#pragma once

#include "../API/Enums.h"

namespace nightshift {

// Mașina de stări: ține starea curentă și permite doar tranzițiile valide.
class GameStateMachine {
public:
    GameState getState() const;
    bool isPlaying() const;

    static bool canTransition(GameState from, GameState to);

    // Întoarce true dacă tranziția a fost permisă și s-a făcut.
    bool transitionTo(GameState newState);

private:
    GameState m_state = GameState::MainMenu;
};

} // namespace nightshift
