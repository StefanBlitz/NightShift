#pragma once
#pragma once

#include <gmock/gmock.h>
#include "IGameObserver.h"

class MockGameObserver : public IGameObserver
{
public:
    MOCK_METHOD(void, onGameStateChanged, (EGameState state), (override));
    MOCK_METHOD(void, onNightStarted, (int night), (override));
    MOCK_METHOD(void, onHourChanged, (int hour), (override));

    MOCK_METHOD(void, onPowerChanged, (int percent), (override));
    MOCK_METHOD(void, onPowerOutage, (), (override));

    MOCK_METHOD(void, onDoorChanged, (ESide side, EDoorState state), (override));
    MOCK_METHOD(void, onLightChanged, (ESide side, ELightState state), (override));
    MOCK_METHOD(void, onMonitorChanged, (EMonitorState state), (override));
    MOCK_METHOD(void, onCameraSelected, (ECamera camera), (override));

    MOCK_METHOD(void, onAnimatronicMoved, (EAnimatronicType type, ERoom from, ERoom to), (override));
    MOCK_METHOD(void, onAnimatronicAttacked, (EAnimatronicType type), (override));
};