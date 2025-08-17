#pragma once
#include "Match.hpp"
#include <iostream>

class FinalMatch : public Match {
public:
    using Match::Match;

    void simulate() override {
        std::cout << "\nFINAL MATCH: " << team1.getName() << " vs " << team2.getName() << std::endl;
        team1.playInnings(overs);
        team2.playInnings(overs);

        std::cout << team1.getName() << " scored: " << team1.getScore() << std::endl;
        std::cout << team2.getName() << " scored: " << team2.getScore() << std::endl;

        if (team1.getScore() > team2.getScore()) {
            winner = &team1;
            loser = &team2;
        }
        else if (team2.getScore() > team1.getScore()) {
            winner = &team2;
            loser = &team1;
        }
        else {
            isTie = true;
            std::cout << "Final Match Tied! No Champion.\n";
            return;
        }

        std::cout << "Tournament Champion: " << winner->getName() << std::endl;
    }
};