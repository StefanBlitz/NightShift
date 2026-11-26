#pragma once

enum class EGameState
{
    MainMenu,
    Playing,
    Paused,
    NightWon,
    GameOver,
    GameWon
};

enum class ESide
{
    Left,
    Right
};

enum class EDoorState
{
    Open,
    Closed
};

enum class ELightState
{
    Off,
    On
};

enum class EMonitorState
{
    Closed,
    Open
};
