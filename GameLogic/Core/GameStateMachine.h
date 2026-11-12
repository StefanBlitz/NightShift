#pragma once

#include "../API/Enums.h"

namespace nightshift {

// Mașina de stări: ține starea curentă și permite doar tranzițiile valide.
class GameStateMachine {
public:
    EGameState getState() const;
    bool isPlaying() const;

    static bool canTransition(EGameState from, EGameState to);

    // Întoarce true dacă tranziția a fost permisă și s-a făcut.
    bool transitionTo(EGameState newState);

private:
    EGameState m_state = EGameState::MainMenu;
};

} // namespace nightshift
