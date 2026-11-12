#pragma once

#include <optional>

#include <gmock/gmock.h>

#include "IAnimatronicSystem.h"
#include "IGameObserver.h"
#include "IRandomGenerator.h"
#include "ITimeSource.h"

namespace nightshift {

class MockTimeSource : public ITimeSource {
public:
    MOCK_METHOD(double, getDeltaSeconds, (), (override));
};

class MockRandomGenerator : public IRandomGenerator {
public:
    MOCK_METHOD(int, nextInt, (int minInclusive, int maxInclusive), (override));
};

class MockGameObserver : public IGameObserver {
public:
    MOCK_METHOD(void, onGameStateChanged, (EGameState newState), (override));
    MOCK_METHOD(void, onHourChanged, (int hour), (override));
    MOCK_METHOD(void, onPowerChanged, (int powerPercent), (override));
    MOCK_METHOD(void, onDoorChanged, (EOfficeSide side, bool isClosed), (override));
    MOCK_METHOD(void, onLightChanged, (EOfficeSide side, bool isOn), (override));
    MOCK_METHOD(void, onMonitorChanged, (bool isOpen), (override));
    MOCK_METHOD(void, onCameraChanged, (ECamera camera), (override));
    MOCK_METHOD(void, onAnimatronicMoved, (EAnimatronicType animatronic, ERoom from, ERoom to),
                (override));
    MOCK_METHOD(void, onPowerOutage, (), (override));
    MOCK_METHOD(void, onJumpscare, (EAnimatronicType attacker), (override));
    MOCK_METHOD(void, onNightWon, (int night), (override));
};

class MockAnimatronicSystem : public IAnimatronicSystem {
public:
    MOCK_METHOD(void, startNight, (int night), (override));
    MOCK_METHOD(void, update, (double deltaSeconds, int hoursPassed), (override));
    MOCK_METHOD(void, onPowerOutage, (), (override));
    MOCK_METHOD(std::optional<EAnimatronicType>, getAttack, (), (const, override));
    MOCK_METHOD(ERoom, getRoom, (EAnimatronicType animatronic), (const, override));
};

} // namespace nightshift
