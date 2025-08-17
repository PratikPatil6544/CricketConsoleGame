#pragma once
#include "Team.hpp"
#include <string>

class Match {
protected:
    Team& team1;
    Team& team2;
    Team* winner;
    Team* loser;
    int overs;
    bool isTie = false;

public:
    Match(Team& t1, Team& t2, int overs)
        : team1(t1), team2(t2), winner(nullptr), loser(nullptr), overs(overs) {
    }

    virtual void simulate() = 0;

    Team* getWinner() const { return winner; }
    Team* getLoser() const { return loser; }
    bool isMatchTied() const { return isTie; }

    std::string getMatchInfo() const {
        return team1.getName() + " vs " + team2.getName();
    }
};