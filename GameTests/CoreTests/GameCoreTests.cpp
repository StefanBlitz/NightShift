#include <memory>
#include <optional>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "CoreMocks.h"
#include "EventDispatcher.h"
#include "Game.h"
#include "GameConfig.h"
#include "Office.h"

using ::testing::_;
using ::testing::InSequence;
using ::testing::NiceMock;
using ::testing::Return;

namespace nightshift {
namespace {

// Joc construit direct din Core, cu timpul și animatronicii controlați prin mock-uri.
class GameCoreTests : public ::testing::Test {
protected:
    void SetUp() override {
        m_config.secondsPerHour = 10.0;
        m_config.hoursPerNight = 6;
        createGame();
    }

    void createGame() {
        auto animatronics = std::make_unique<NiceMock<MockAnimatronicSystem>>();
        m_animatronics = animatronics.get();
        ON_CALL(*m_animatronics, getAttack()).WillByDefault(Return(std::nullopt));
        m_game = std::make_unique<Game>(m_config, m_time, m_dispatcher, m_office,
                                        std::move(animatronics));
    }

    void startNight() {
        EXPECT_CALL(*m_time, getDeltaSeconds()).WillOnce(Return(0.0));
        m_game->startNewNight();
    }

    void updateBy(double seconds) {
        EXPECT_CALL(*m_time, getDeltaSeconds()).WillOnce(Return(seconds));
        m_game->update();
    }

    GameConfig m_config;
    std::shared_ptr<NiceMock<MockTimeSource>> m_time =
        std::make_shared<NiceMock<MockTimeSource>>();
    std::shared_ptr<EventDispatcher> m_dispatcher = std::make_shared<EventDispatcher>();
    std::shared_ptr<Office> m_office = std::make_shared<Office>();
    NiceMock<MockAnimatronicSystem>* m_animatronics = nullptr;  // deținut de m_game
    std::unique_ptr<Game> m_game;
};

TEST_F(GameCoreTests, StartNightForwardsNightNumberToAnimatronics) {
    EXPECT_CALL(*m_animatronics, startNight(1)).Times(1);
    startNight();
}

TEST_F(GameCoreTests, UpdateReceivesZeroHoursAtStartOfNight) {
    startNight();
    EXPECT_CALL(*m_animatronics, update(5.0, 0)).Times(1);
    updateBy(5.0);
}

TEST_F(GameCoreTests, UpdateReceivesHoursPassedAfterClockAdvances) {
    startNight();
    {
        InSequence sequence;
        EXPECT_CALL(*m_animatronics, update(9.0, 0)).Times(1);
        EXPECT_CALL(*m_animatronics, update(1.0, 1)).Times(1);   // exact 10 s: ora 1
        EXPECT_CALL(*m_animatronics, update(25.0, 3)).Times(1);  // 35 s: ora 3
    }
    updateBy(9.0);
    updateBy(1.0);
    updateBy(25.0);
}

TEST_F(GameCoreTests, AnimatronicsAreNotUpdatedWhenNightIsWon) {
    startNight();
    EXPECT_CALL(*m_animatronics, update(_, _)).Times(0);
    updateBy(60.0);  // 6 ore * 10 s
    EXPECT_EQ(m_game->getState(), EGameState::NightWon);
}

TEST_F(GameCoreTests, AnimatronicsAreNotUpdatedWhilePaused) {
    startNight();
    m_game->pause();
    EXPECT_CALL(*m_animatronics, update(_, _)).Times(0);
    updateBy(5.0);
}

TEST_F(GameCoreTests, AttackCausesJumpscareAndGameOver) {
    auto observer = std::make_shared<NiceMock<MockGameObserver>>();
    m_game->addObserver(observer);
    startNight();

    EXPECT_CALL(*m_animatronics, getAttack())
        .WillOnce(Return(std::optional<EAnimatronicType>(EAnimatronicType::Chica)));
    EXPECT_CALL(*observer, onJumpscare(EAnimatronicType::Chica)).Times(1);
    EXPECT_CALL(*observer, onGameStateChanged(EGameState::GameOver)).Times(1);

    updateBy(1.0);
    EXPECT_EQ(m_game->getState(), EGameState::GameOver);
}

TEST_F(GameCoreTests, SharedOfficeSeesPlayerActions) {
    startNight();
    m_game->toggleDoor(EOfficeSide::Right);
    m_game->toggleMonitor();
    m_game->selectCamera(ECamera::Cam1C);

    // Același obiect pe care îl primește și sistemul de animatronici.
    const IOfficeState& state = *m_office;
    EXPECT_TRUE(state.isDoorClosed(EOfficeSide::Right));
    ASSERT_TRUE(state.getWatchedCamera().has_value());
    EXPECT_EQ(*state.getWatchedCamera(), ECamera::Cam1C);
}

TEST_F(GameCoreTests, AnimatronicMovedFromNotifierReachesGameObservers) {
    auto observer = std::make_shared<NiceMock<MockGameObserver>>();
    m_game->addObserver(observer);

    EXPECT_CALL(*observer,
                onAnimatronicMoved(EAnimatronicType::Freddy, ERoom::ShowStage, ERoom::DiningArea))
        .Times(1);

    // Așa va anunța sistemul lui Vlad, prin dispatcher-ul împărțit cu Game.
    IGameEventNotifier& notifier = *m_dispatcher;
    notifier.notifyAnimatronicMoved(EAnimatronicType::Freddy, ERoom::ShowStage, ERoom::DiningArea);
}

TEST_F(GameCoreTests, PowerOutageIsForwardedToAnimatronics) {
    m_config.startPower = 1.0;
    m_config.baseDrainPerSecond = 1.0;
    createGame();
    startNight();

    EXPECT_CALL(*m_animatronics, onPowerOutage()).Times(1);
    updateBy(2.0);
    EXPECT_TRUE(m_office->isPowerOut());
}

} // namespace
} // namespace nightshift
