#pragma once

// Enum-urile publice ale jocului. Fac parte din API, deci se modifică
// doar prin Pull Request aprobat de toată echipa.

namespace nightshift {

// Stările jocului (mașina de stări din Core/GameStateMachine).
enum class EGameState {
    MainMenu,
    Playing,
    Paused,
    GameOver,
    NightWon
};

// Partea biroului: pentru uși și lumini.
enum class EOfficeSide {
    Left,
    Right
};

// Încăperile clădirii. Harta (legăturile dintre ele) o face Vlad.
enum class ERoom {
    ShowStage,
    DiningArea,
    PirateCove,
    Backstage,
    Restrooms,
    Kitchen,
    SupplyCloset,
    WestHall,
    WestHallCorner,
    EastHall,
    EastHallCorner,
    LeftDoor,
    RightDoor,
    Office
};

// Camerele de supraveghere afișate pe monitor.
enum class ECamera {
    Cam1A, // Show Stage
    Cam1B, // Dining Area
    Cam1C, // Pirate Cove
    Cam2A, // West Hall
    Cam2B, // West Hall Corner
    Cam3,  // Supply Closet
    Cam4A, // East Hall
    Cam4B, // East Hall Corner
    Cam5,  // Backstage
    Cam6,  // Kitchen (doar sunet)
    Cam7   // Restrooms
};

// Animatronicii.
enum class EAnimatronicType {
    Freddy,
    Bonnie,
    Chica,
    Foxy
};

} // namespace nightshift
