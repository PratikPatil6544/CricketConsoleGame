#pragma once
#include "Team.hpp"
#include "Match.hpp"
#include "NormalMatch.hpp"
#include "FinalMatch.hpp"
#include "MatchFactory.hpp"
#include <vector>
#include <string>
#include <map>
#include <memory>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <random>

class TournamentManager {
    std::vector<std::shared_ptr<Match>> matches;
    std::vector<std::shared_ptr<Match>> playedMatches;
    std::vector<std::string> matchResults;
    std::map<std::string, int> pointsTable;
    bool finalPlayed = false;
    std::vector<Team>* teams;
    int overs;

public:
    TournamentManager(std::vector<Team>& teamsRef, int overs);

    TournamentManager(TournamentManager&&) = default;
    TournamentManager& operator=(TournamentManager&&) = default;
    TournamentManager(const TournamentManager&) = delete;
    TournamentManager& operator=(const TournamentManager&) = delete;

    void scheduleMatches();
    std::string getTournamentWinnerName() const;
    void playNextMatch();
    void simulateRemainingMatches();
    bool allMatchesPlayed() const;
    void playFinalMatch();
    void showScoreboard() const;
    void showTeams() const;
    bool isFinalPlayed() const;
    void resetTournament();
};