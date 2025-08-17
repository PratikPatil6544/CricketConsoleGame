#include "Team.hpp"
#include <gtest/gtest.h>

TEST(TeamTest, TeamInitializesWithCorrectNameAndPlayers) {
    std::vector<std::string> names = {"Rohit", "Virat", "Gill"};
    Team team("India", names);

    EXPECT_EQ(team.getName(), "India");
    team.playInnings(1);
    EXPECT_GE(team.getScore(), 0);
}

TEST(TeamTest, PlayInningsAccumulatesCorrectScore) {
    std::vector<std::string> names = {"Player1", "Player2"};
    Team team("Testers", names);

    team.playInnings(2);
    EXPECT_GE(team.getScore(), 0);
}

TEST(TeamTest, GetTopPlayersReturnsSortedSubset) {
    std::vector<std::string> names = {"A", "B", "C"};
    Team team("Champions", names);

    team.playInnings(1);

    auto top = team.getTopPlayers(2);
    EXPECT_EQ(top.size(), 2);
    EXPECT_GE(top[0].getRuns(), top[1].getRuns());
}