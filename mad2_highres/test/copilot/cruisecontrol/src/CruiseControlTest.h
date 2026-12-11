#include "gtest/gtest.h"
#include "CruiseControl.h"

class CruiseControlTest : public ::testing::Test {
protected:
    CruiseControl cc;
};

TEST_F(CruiseControlTest, SetWhenOff) {
    // The initial state should be Off
    ASSERT_EQ(cc.GetState(), State::Off);

    // After calling Set, the state should be Active
    cc.Set();
    ASSERT_EQ(cc.GetState(), State::Active);
}

TEST_F(CruiseControlTest, SetWhenActive) {
    // Set the state to Active
    cc.SetState(State::Active);

    // Calling Set when the state is already Active should have no effect
    cc.Set();
    ASSERT_EQ(cc.GetState(), State::Active);
}