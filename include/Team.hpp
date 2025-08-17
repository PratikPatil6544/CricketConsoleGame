#pragma once
#include "Player.hpp"
#include <string>
#include <vector>
#include <algorithm>

class Team {
    std::string name;
    std::vector<Player> players;
    int totalScore;

public:
    Team(std::string name, const std::vector<std::string>& playerNames);

    void playInnings(int overs);
    std::vector<Player> getTopPlayers(int n = 2) const;
    int getScore() const;
    std::string getName() const;
};