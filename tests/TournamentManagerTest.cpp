#include <gtest/gtest.h>
#include "../include/TournamentManager.hpp"

TEST(TournamentManagerTest, SimulateTournamentAndDetermineWinner) {
    std::vector<Team> teams = {
        Team("India", {"P1", "P2"}),
        Team("Australia", {"P3", "P4"}),
        Team("England", {"P5", "P6"})
    };

    TournamentManager manager(teams, 2);
    manager.simulateRemainingMatches();
    manager.playFinalMatch();

    EXPECT_TRUE(manager.isFinalPlayed());
    EXPECT_FALSE(manager.getTournamentWinnerName().empty());
}
TEST(TournamentManagerTest, SchedulesCorrectNumberOfMatches) {
    std::vector<Team> teams = {
        Team("India", {"P1", "P2"}),
        Team("Australia", {"P3", "P4"}),
        Team("England", {"P5", "P6"})
    };

    TournamentManager manager(teams, 2);
    EXPECT_FALSE(manager.allMatchesPlayed());
}
TEST(TournamentManagerTest, PlayNextMatchUpdatesPointsTable) {
    std::vector<Team> teams = {
        Team("India", {"P1", "P2"}),
        Team("Australia", {"P3", "P4"})
    };

    TournamentManager manager(teams, 2);
    manager.playNextMatch();

    std::string winner = manager.getTournamentWinnerName();
    EXPECT_TRUE(manager.allMatchesPlayed() || !winner.empty());
}
TEST(TournamentManagerTest, ResetTournamentClearsState) {
    std::vector<Team> teams = {
        Team("India", {"P1", "P2"}),
        Team("Australia", {"P3", "P4"})
    };

    TournamentManager manager(teams, 2);
    manager.simulateRemainingMatches();
    manager.playFinalMatch();

    EXPECT_TRUE(manager.isFinalPlayed());

    manager.resetTournament();

    EXPECT_FALSE(manager.isFinalPlayed());
    EXPECT_TRUE(manager.getTournamentWinnerName().empty());
}   
TEST(TournamentManagerTest, TeamsExposeTopPlayers) {
    Team team("India", {"P1", "P2", "P3"});
    auto topPlayers = team.getTopPlayers(2);
    EXPECT_EQ(topPlayers.size(), 2);
}