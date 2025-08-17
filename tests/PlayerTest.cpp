#include "Player.hpp"
#include <gtest/gtest.h>

TEST(PlayerTest, PlayAssignsScoreInExpectedRange) {
    Player p("Dravid");
    p.play(3); 

    int runs = p.getRuns();
    EXPECT_GE(runs, 0);
    EXPECT_LE(runs, 30);
    EXPECT_EQ(p.getName(), "Dravid");
}

TEST(PlayerTest, DefaultConstructorScoreInExpectedRange) {
    Player p;
    p.play(2);

    int runs = p.getRuns();
    EXPECT_GE(runs, 0);
    EXPECT_LE(runs, 20);
    EXPECT_EQ(p.getName(), "Unknown");
}
