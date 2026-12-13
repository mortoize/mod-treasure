// SPDX-License-Identifier: AGPL-3.0-or-later
#include "TreasureLifecycle.h"

#include <gtest/gtest.h>

TEST(TreasureLifecycleTest, ReopeningPartialLootKeepsOriginalDeadline)
{
    TreasureLifecycle::Cycle cycle;
    ASSERT_TRUE(cycle.Claim(100, 21600));
    EXPECT_FALSE(cycle.Claim(120, 21600));
    EXPECT_EQ(cycle.Deadline, 21700u);
    EXPECT_EQ(cycle.Remaining(130), 21570u);
}

TEST(TreasureLifecycleTest, NewRollRequiresRespawnReset)
{
    TreasureLifecycle::Cycle cycle;
    ASSERT_TRUE(cycle.Claim(100, 86400));
    EXPECT_FALSE(cycle.Claim(86501, 86400));
    EXPECT_EQ(cycle.Remaining(86501), 1u);
    cycle.Finalized = true;
    cycle.Reset();
    EXPECT_FALSE(cycle.Finalized);
    ASSERT_TRUE(cycle.Claim(86502, 86400));
    EXPECT_EQ(cycle.Deadline, 172902u);
}

TEST(TreasureLifecycleTest, ZeroDelayCannotCreateInstantReroll)
{
    TreasureLifecycle::Cycle cycle;
    ASSERT_TRUE(cycle.Claim(100, 0));
    EXPECT_EQ(cycle.Deadline, 101u);
    EXPECT_EQ(cycle.Remaining(100), 1u);
    EXPECT_FALSE(cycle.Claim(100, 0));
}

TEST(TreasureLifecycleTest, RejectsForeignSpawnsIncludingUlduarCache)
{
    EXPECT_FALSE(TreasureLifecycle::IsEntry(194201));
    EXPECT_FALSE(TreasureLifecycle::IsEntry(990203));
    EXPECT_FALSE(TreasureLifecycle::IsEntry(990209));
    for (uint32_t entry : {990200u, 990201u, 990202u, 990210u, 990211u, 990212u})
        EXPECT_TRUE(TreasureLifecycle::IsEntry(entry));
}
