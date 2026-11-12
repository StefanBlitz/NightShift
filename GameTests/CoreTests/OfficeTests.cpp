#include <gtest/gtest.h>

#include "Office.h"

namespace nightshift {
namespace {

TEST(OfficeTests, WatchedCameraIsEmptyWhileMonitorIsClosed) {
    Office office;
    EXPECT_FALSE(office.getWatchedCamera().has_value());
}

TEST(OfficeTests, WatchedCameraIsSelectedCameraWhileMonitorIsOpen) {
    Office office;
    office.toggleMonitor();
    office.selectCamera(ECamera::Cam2B);

    ASSERT_TRUE(office.getWatchedCamera().has_value());
    EXPECT_EQ(*office.getWatchedCamera(), ECamera::Cam2B);
}

TEST(OfficeTests, WatchedCameraIsEmptyAfterMonitorIsClosedAgain) {
    Office office;
    office.toggleMonitor();
    office.selectCamera(ECamera::Cam4A);
    office.toggleMonitor();

    EXPECT_FALSE(office.getWatchedCamera().has_value());
    EXPECT_EQ(office.getSelectedCamera(), ECamera::Cam4A);  // selecția rămâne ținută minte
}

TEST(OfficeTests, WatchedCameraIsEmptyAfterPowerOutage) {
    Office office;
    office.toggleMonitor();
    office.cutPower();

    EXPECT_FALSE(office.getWatchedCamera().has_value());
    EXPECT_TRUE(office.isPowerOut());
}

TEST(OfficeTests, OfficeStateInterfaceReflectsDoorsAndLights) {
    Office office;
    office.toggleDoor(EOfficeSide::Left);
    office.toggleLight(EOfficeSide::Right);

    const IOfficeState& state = office;
    EXPECT_TRUE(state.isDoorClosed(EOfficeSide::Left));
    EXPECT_FALSE(state.isDoorClosed(EOfficeSide::Right));
    EXPECT_FALSE(state.isLightOn(EOfficeSide::Left));
    EXPECT_TRUE(state.isLightOn(EOfficeSide::Right));
    EXPECT_FALSE(state.isPowerOut());
}

} // namespace
} // namespace nightshift
