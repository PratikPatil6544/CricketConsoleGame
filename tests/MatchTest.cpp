#include <gtest/gtest.h>
#include "../include/NormalMatch.hpp"
#include "../include/FinalMatch.hpp"

TEST(MatchTest, NormalMatchDeterminesWinnerCorrectly) {
    Team t1("A", {"P1"});
    Team t2("B", {"P2"});
    NormalMatch match(t1, t2, 2);
    match.simulate();

    EXPECT_TRUE(match.getWinner() != nullptr || match.isMatchTied());
    EXPECT_EQ(match.getMatchInfo(), "A vs B");
}

TEST(MatchTest, FinalMatchHandlesTie) {
    Team t1("A", {"P1"});
    Team t2("B", {"P2"});
    FinalMatch match(t1, t2, 2);
    match.simulate();

    EXPECT_TRUE(match.getWinner() != nullptr || match.isMatchTied());
}
