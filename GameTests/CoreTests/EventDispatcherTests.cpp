#include <memory>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "CoreMocks.h"
#include "EventDispatcher.h"

using ::testing::StrictMock;

namespace nightshift {
namespace {

TEST(EventDispatcherTests, NotifyAnimatronicMovedReachesEveryObserverExactlyOnce) {
    EventDispatcher dispatcher;
    auto first = std::make_shared<StrictMock<MockGameObserver>>();
    auto second = std::make_shared<StrictMock<MockGameObserver>>();
    dispatcher.addObserver(first);
    dispatcher.addObserver(second);

    EXPECT_CALL(*first,
                onAnimatronicMoved(EAnimatronicType::Bonnie, ERoom::ShowStage, ERoom::DiningArea))
        .Times(1);
    EXPECT_CALL(*second,
                onAnimatronicMoved(EAnimatronicType::Bonnie, ERoom::ShowStage, ERoom::DiningArea))
        .Times(1);

    IGameEventNotifier& notifier = dispatcher;
    notifier.notifyAnimatronicMoved(EAnimatronicType::Bonnie, ERoom::ShowStage, ERoom::DiningArea);
}

TEST(EventDispatcherTests, NotifyAnimatronicMovedSkipsRemovedObserver) {
    EventDispatcher dispatcher;
    auto observer = std::make_shared<StrictMock<MockGameObserver>>();
    dispatcher.addObserver(observer);
    dispatcher.removeObserver(observer);

    // StrictMock: orice apel ar face testul să pice.
    dispatcher.notifyAnimatronicMoved(EAnimatronicType::Chica, ERoom::Kitchen, ERoom::EastHall);
}

TEST(EventDispatcherTests, AddingSameObserverTwiceNotifiesItOnce) {
    EventDispatcher dispatcher;
    auto observer = std::make_shared<StrictMock<MockGameObserver>>();
    dispatcher.addObserver(observer);
    dispatcher.addObserver(observer);

    EXPECT_EQ(dispatcher.getObserverCount(), 1u);
    EXPECT_CALL(*observer,
                onAnimatronicMoved(EAnimatronicType::Foxy, ERoom::PirateCove, ERoom::WestHall))
        .Times(1);
    dispatcher.notifyAnimatronicMoved(EAnimatronicType::Foxy, ERoom::PirateCove, ERoom::WestHall);
}

} // namespace
} // namespace nightshift
