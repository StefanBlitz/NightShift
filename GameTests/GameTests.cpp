#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <memory>
#include <algorithm>

#include "GameConfig.h"
#include "GameFactory.h"
#include "MockGameObserver.h"
#include "MockRandomGenerator.h"
#include "AnimatronicConfig.h"

using ::testing::AtLeast;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::StrictMock;

class GameObserverTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        mockRng = std::make_shared<NiceMock<MockRandomGenerator>>();
        ON_CALL(*mockRng, nextInt(_, _)).WillByDefault(Return(100));

        observer = std::make_shared<StrictMock<MockGameObserver>>();
        game = createGame(mockRng);
        game->addObserver(observer);
        timeSinceLastCameraCheck = 0.0;
    }

    void startGameAndClearSetupEvents()
    {
        EXPECT_CALL(*observer, onGameStateChanged(EGameState::Playing)).Times(1);
        EXPECT_CALL(*observer, onNightStarted(1)).Times(1);
        EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());
        EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());
        EXPECT_CALL(*observer, onCameraSelected(_)).Times(AnyNumber());

        game->startNewGame();
        game->selectCamera(ECamera::Stage);
        ::testing::Mock::VerifyAndClearExpectations(observer.get());
    }

    void advanceTime(double totalSeconds, bool keepFerretWatched = true)
    {
        double elapsed = 0.0;

        while (elapsed + 1e-9 < totalSeconds)
        {
            double step = std::min(GameConfig::maxUpdateStepSeconds, totalSeconds - elapsed);

            if (keepFerretWatched &&
                game->getState() == EGameState::Playing &&
                !game->isPowerOut() &&
                game->getMonitorState() == EMonitorState::Closed &&
                timeSinceLastCameraCheck >= 20.0)
            {
                EXPECT_CALL(*observer, onMonitorChanged(_)).Times(AnyNumber());
                game->toggleMonitor();
                game->update(step);
                game->toggleMonitor();
                timeSinceLastCameraCheck = 0.0;
            }
            else
            {
                game->update(step);
                timeSinceLastCameraCheck += step;
            }

            elapsed += step;
        }
    }

    std::shared_ptr<NiceMock<MockRandomGenerator>> mockRng;
    std::shared_ptr<StrictMock<MockGameObserver>> observer;
    std::unique_ptr<IGame> game;
    double timeSinceLastCameraCheck = 0.0;
};

TEST_F(GameObserverTest, StartsInMainMenuWithFullPower)
{
    EXPECT_EQ(game->getState(), EGameState::MainMenu);
    EXPECT_EQ(game->getPowerPercent(), 100);
    EXPECT_FALSE(game->isPowerOut());
    EXPECT_FALSE(game->canContinue());
}

TEST_F(GameObserverTest, StartNewGameNotifiesObserverAndTransitionsToPlaying)
{
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Playing)).Times(1);
    EXPECT_CALL(*observer, onNightStarted(1)).Times(1);
    EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onPowerChanged(100)).Times(AnyNumber());

    game->startNewGame();

    EXPECT_EQ(game->getState(), EGameState::Playing);
    EXPECT_EQ(game->getNight(), 1);
}

TEST_F(GameObserverTest, DoorAndLightControlsNotifyObserverWithExactParameters)
{
    startGameAndClearSetupEvents();

    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onLightChanged(ESide::Right, ELightState::On)).Times(1);

    game->toggleDoor(ESide::Left);
    game->toggleLight(ESide::Right);

    EXPECT_EQ(game->getDoorState(ESide::Left), EDoorState::Closed);
    EXPECT_EQ(game->getLightState(ESide::Right), ELightState::On);
}

TEST_F(GameObserverTest, PowerDrainsAtBaseRateAndFasterWithClosedDoors)
{
    startGameAndClearSetupEvents();

    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());

   
    advanceTime(50.0);
    EXPECT_EQ(game->getPowerPercent(), 96);

    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onDoorChanged(ESide::Right, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());
    game->toggleDoor(ESide::Left);
    game->toggleDoor(ESide::Right);

    advanceTime(50.0);
    EXPECT_EQ(game->getPowerPercent(), 82);
}

TEST_F(GameObserverTest, PowerOutageAtZeroPercentOpensDoorsAndBlocksControls)
{
    startGameAndClearSetupEvents();

    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());

    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onDoorChanged(ESide::Right, EDoorState::Closed)).Times(1);
    game->toggleDoor(ESide::Left);
    game->toggleDoor(ESide::Right);

    EXPECT_CALL(*observer, onPowerOutage()).Times(1);
    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Open)).Times(1);
    EXPECT_CALL(*observer, onDoorChanged(ESide::Right, EDoorState::Open)).Times(1);

    advanceTime(360.0);

    EXPECT_EQ(game->getPowerPercent(), 0);
    EXPECT_TRUE(game->isPowerOut());
    EXPECT_EQ(game->getDoorState(ESide::Left), EDoorState::Open);
    EXPECT_EQ(game->getDoorState(ESide::Right), EDoorState::Open);

    game->toggleDoor(ESide::Left);
    EXPECT_EQ(game->getDoorState(ESide::Left), EDoorState::Open);
}

TEST_F(GameObserverTest, ClockAdvancesEachHourAndWinsNightAfterSixHours)
{
    startGameAndClearSetupEvents();

    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());
    const int initialHour = game->getHour();

    EXPECT_CALL(*observer, onHourChanged(initialHour + 1)).Times(1);
    advanceTime(GameConfig::secondsPerHour);
    EXPECT_EQ(game->getHour(), initialHour + 1);
    EXPECT_EQ(game->getState(), EGameState::Playing);

    EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::NightWon)).Times(1);
    advanceTime(GameConfig::secondsPerHour * (GameConfig::hoursPerNight - 1));

    EXPECT_EQ(game->getState(), EGameState::NightWon);
    EXPECT_TRUE(game->canContinue());
}

TEST_F(GameObserverTest, PauseFreezesClockAndPowerDrain)
{
    startGameAndClearSetupEvents();

    const int hourBeforePause = game->getHour();
    const int powerBeforePause = game->getPowerPercent();

    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Paused)).Times(1);
    game->pause();
    EXPECT_EQ(game->getState(), EGameState::Paused);

    advanceTime(GameConfig::secondsPerHour);
    EXPECT_EQ(game->getHour(), hourBeforePause);
    EXPECT_EQ(game->getPowerPercent(), powerBeforePause);

    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Playing)).Times(1);
    game->resume();
    EXPECT_EQ(game->getState(), EGameState::Playing);
}

TEST_F(GameObserverTest, FerretDashesAndAttacksWhenUnwatchedAndDoorOpen)
{
    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());

    const auto initialStage = game->getAnimatronicsOnCamera(ECamera::Stage);
    EXPECT_NE(std::find(initialStage.begin(), initialStage.end(), EAnimatronicType::Ferret), initialStage.end());

    EXPECT_CALL(*observer, onAnimatronicMoved(EAnimatronicType::Ferret, ERoom::Stage, ERoom::LeftDoor)).Times(1);
    advanceTime(AnimatronicConfig::ferretUnwatchedSecondsBeforeDash + 0.2, false);

    EXPECT_CALL(*observer, onAnimatronicAttacked(EAnimatronicType::Ferret)).Times(1);
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::GameOver)).Times(1);
    advanceTime(AnimatronicConfig::attackDelaySeconds + 0.2, false);

    EXPECT_EQ(game->getState(), EGameState::GameOver);
}

TEST_F(GameObserverTest, ClosedDoorBlocksFerretAttackAndReturnsHimToStage)
{
    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());

    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Closed)).Times(1);
    game->toggleDoor(ESide::Left);

    EXPECT_CALL(*observer, onAnimatronicMoved(EAnimatronicType::Ferret, ERoom::Stage, ERoom::LeftDoor)).Times(1);
    EXPECT_CALL(*observer, onAnimatronicMoved(EAnimatronicType::Ferret, ERoom::LeftDoor, ERoom::Stage)).Times(1);

    advanceTime(AnimatronicConfig::ferretUnwatchedSecondsBeforeDash + AnimatronicConfig::attackDelaySeconds + 0.5, false);

    EXPECT_EQ(game->getState(), EGameState::Playing);
}

TEST_F(GameObserverTest, AnimatronicsMoveWhenRandomRollSucceeds)
{
    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());

    ON_CALL(*mockRng, nextInt(_, _)).WillByDefault(Return(1));

    EXPECT_CALL(*observer, onAnimatronicMoved(_, _, _)).Times(AtLeast(1));
    advanceTime(AnimatronicConfig::moveIntervalSeconds + 0.5, true);
}

TEST_F(GameObserverTest, ContinueGameAdvancesNightAndReturnToMenuResetsState)
{
    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onHourChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::NightWon)).Times(1);

    advanceTime(GameConfig::secondsPerHour * GameConfig::hoursPerNight, true);
    ASSERT_EQ(game->getState(), EGameState::NightWon);
    ASSERT_TRUE(game->canContinue());

    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Playing)).Times(1);
    EXPECT_CALL(*observer, onNightStarted(2)).Times(1);
    game->continueGame();

    EXPECT_EQ(game->getState(), EGameState::Playing);
    EXPECT_EQ(game->getNight(), 2);
    EXPECT_EQ(game->getPowerPercent(), 100);

    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Paused)).Times(1);
    game->pause();

    EXPECT_CALL(*observer, onGameStateChanged(EGameState::MainMenu)).Times(1);
    game->returnToMenu();
    EXPECT_EQ(game->getState(), EGameState::MainMenu);
}

TEST_F(GameObserverTest, ControlsAreIgnoredWhenNotInPlayingState)
{
    game->toggleDoor(ESide::Left);
    game->toggleLight(ESide::Right);
    game->toggleMonitor();
    game->selectCamera(ECamera::Stage);
    game->pause();
    game->resume();
    game->continueGame();
    game->update(0.1);

    EXPECT_EQ(game->getState(), EGameState::MainMenu);
    EXPECT_EQ(game->getDoorState(ESide::Left), EDoorState::Open);
    EXPECT_EQ(game->getLightState(ESide::Right), ELightState::Off);
    EXPECT_EQ(game->getMonitorState(), EMonitorState::Closed);

    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::Paused)).Times(1);
    game->pause();

    game->toggleDoor(ESide::Left);
    game->toggleLight(ESide::Right);
    game->toggleMonitor();
    game->continueGame();

    EXPECT_EQ(game->getDoorState(ESide::Left), EDoorState::Open);
    EXPECT_EQ(game->getLightState(ESide::Right), ELightState::Off);
    EXPECT_EQ(game->getMonitorState(), EMonitorState::Closed);
}

TEST_F(GameObserverTest, BothClosedDoorsBlockAdvancingAnimatronics)
{
    startGameAndClearSetupEvents();
    EXPECT_CALL(*observer, onPowerChanged(_)).Times(AnyNumber());
    EXPECT_CALL(*observer, onAnimatronicMoved(_, _, _)).Times(AnyNumber());

    EXPECT_CALL(*observer, onDoorChanged(ESide::Left, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onDoorChanged(ESide::Right, EDoorState::Closed)).Times(1);
    EXPECT_CALL(*observer, onLightChanged(ESide::Left, ELightState::On)).Times(1);
    EXPECT_CALL(*observer, onLightChanged(ESide::Right, ELightState::On)).Times(1);

    game->toggleDoor(ESide::Left);
    game->toggleDoor(ESide::Right);
    game->toggleLight(ESide::Left);
    game->toggleLight(ESide::Right);

    ON_CALL(*mockRng, nextInt(_, _)).WillByDefault(Return(1));
    advanceTime(AnimatronicConfig::moveIntervalSeconds * 4.0, true);

    EXPECT_EQ(game->getState(), EGameState::Playing);
}

TEST(DefaultGameFactoryTest, CreateGameWithoutMockUsesStandardRandomGenerator)
{
    auto defaultGame = createGame(nullptr);
    ASSERT_NE(defaultGame, nullptr);

    defaultGame->startNewGame();
    EXPECT_EQ(defaultGame->getState(), EGameState::Playing);

    for (int i = 0; i < 60; ++i)
    {
        defaultGame->update(0.1);
    }

    EXPECT_EQ(defaultGame->getState(), EGameState::Playing);
}
int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}