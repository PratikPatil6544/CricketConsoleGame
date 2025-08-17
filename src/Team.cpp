#include "Team.hpp"

Team::Team(std::string name, const std::vector<std::string>& playerNames)
    : name(name), totalScore(0) {
    for (const auto& pname : playerNames)
        players.emplace_back(pname);
}

void Team::playInnings(int overs) {
    totalScore = 0;
    for (auto& player : players) {
        player.play(overs);
        totalScore += player.getRuns();
    }
}

std::vector<Player> Team::getTopPlayers(int n) const {
    std::vector<Player> sorted = players;
    std::sort(sorted.begin(), sorted.end(), [](const Player& a, const Player& b) {
        return a.getRuns() > b.getRuns();
        });
    sorted.resize(std::min(n, static_cast<int>(sorted.size())));
    return sorted;
}

int Team::getScore() const {
    return totalScore;
}

std::string Team::getName() const {
    return name;
}