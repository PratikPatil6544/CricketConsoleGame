#include "TournamentManager.hpp"

TournamentManager::TournamentManager(std::vector<Team>& teamsRef, int overs)
    : teams(&teamsRef), overs(overs) {
    scheduleMatches();
}

void TournamentManager::scheduleMatches() {
    std::vector<std::pair<int, int>> matchPairs;
    for (size_t i = 0; i < teams->size(); ++i)
        for (size_t j = i + 1; j < teams->size(); ++j)
            matchPairs.emplace_back(i, j);

    std::shuffle(matchPairs.begin(), matchPairs.end(), std::mt19937(std::random_device{}()));

    for (auto& pair : matchPairs)
        matches.push_back(MatchFactory::createMatch(MatchType::Normal, (*teams)[pair.first], (*teams)[pair.second],overs));

    std::cout << "\nTournament Match Schedule:\n";
    for (const auto& match : matches)
        std::cout << "- " << match->getMatchInfo() << std::endl;
}

std::string TournamentManager::getTournamentWinnerName() const {
    if (!finalPlayed) return "";

    std::vector<Team*> sortedTeams;
    for (auto& team : *teams)
        sortedTeams.push_back(&team);

    std::sort(sortedTeams.begin(), sortedTeams.end(), [&](Team* a, Team* b) {
        int pa = pointsTable.count(a->getName()) ? pointsTable.at(a->getName()) : 0;
        int pb = pointsTable.count(b->getName()) ? pointsTable.at(b->getName()) : 0;
        return pa != pb ? pa > pb : a->getScore() > b->getScore();
        });

    return sortedTeams[0]->getName();
}

void TournamentManager::playNextMatch() {
    if (!matches.empty()) {
        auto match = matches.front();
        match->simulate();
        playedMatches.push_back(match);
        matches.erase(matches.begin());

        if (match->isMatchTied()) {
            std::string teamA = match->getMatchInfo().substr(0, match->getMatchInfo().find(" vs "));
            std::string teamB = match->getMatchInfo().substr(match->getMatchInfo().find(" vs ") + 4);
            pointsTable[teamA] += 1;
            pointsTable[teamB] += 1;
            matchResults.push_back(match->getMatchInfo() + " → Tied");
        }
        else {
            std::string result = match->getMatchInfo() + " → Winner: " + match->getWinner()->getName();
            matchResults.push_back(result);
            pointsTable[match->getWinner()->getName()] += 2;
        }
    }
}

void TournamentManager::simulateRemainingMatches() {
    while (!matches.empty())
        playNextMatch();
}

bool TournamentManager::allMatchesPlayed() const {
    return matches.empty();
}

void TournamentManager::playFinalMatch() {
    if (finalPlayed) {
        std::cout << "Final match already played.\n";
        return;
    }

    std::vector<Team*> sortedTeams;
    for (auto& team : *teams)
        sortedTeams.push_back(&team);

    std::sort(sortedTeams.begin(), sortedTeams.end(), [&](Team* a, Team* b) {
        int pa = pointsTable[a->getName()];
        int pb = pointsTable[b->getName()];
        return pa != pb ? pa > pb : a->getScore() > b->getScore();
        });

    auto final = MatchFactory::createMatch(MatchType::Final, *sortedTeams[0], *sortedTeams[1], overs);
    final->simulate();
    finalPlayed = true;
}

void TournamentManager::showScoreboard() const {
    std::cout << "\n==================== SCOREBOARD ====================\n";

    std::cout << "\nMatch Results:\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << std::setw(30) << std::left << "Match"
        << "|| " << "Result" << std::endl;
    std::cout << "-------------------------------------------------------------\n";
    for (const auto& result : matchResults)
        std::cout << std::setw(30) << std::left << result.substr(0, result.find("→") - 1)
        << "|| " << result.substr(result.find("→") + 2) << std::endl;
    std::cout << "-------------------------------------------------------------\n";

    std::cout << "\nPoints Table:\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << std::setw(20) << std::left << "Team Name"
        << "|| " << std::setw(9) << std::left << "Points"
        << "|| " << "Total Runs" << std::endl;
    std::cout << "-------------------------------------------------------------\n";
    for (const auto& team : *teams) {
        int points = pointsTable.count(team.getName()) ? pointsTable.at(team.getName()) : 0;
        std::cout << std::setw(20) << std::left << team.getName()
            << "|| " << std::setw(9) << std::left << points
            << "|| " << team.getScore() << std::endl;
    }
    std::cout << "-------------------------------------------------------------\n";

    std::cout << "\nTop Players:\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << std::setw(20) << std::left << "Team"
        << "|| " << std::setw(20) << std::left << "Player"
        << "|| " << "Runs" << std::endl;
    std::cout << "-------------------------------------------------------------\n";
    for (const auto& team : *teams) {
        auto topPlayers = team.getTopPlayers();
        for (const auto& player : topPlayers) {
            std::cout << std::setw(20) << std::left << team.getName()
                << "|| " << std::setw(20) << std::left << player.getName()
                << "|| " << player.getRuns() << std::endl;
        }
    }
    std::cout << "-------------------------------------------------------------\n";

    if (finalPlayed) {
        std::cout << "\n>>> Tournament Winner: " << getTournamentWinnerName() << " <<<\n";
    }

    std::cout << "===============================================================\n";
}

void TournamentManager::showTeams() const {
    for (const auto& team : *teams) {
        std::cout << "\n" << team.getName() << " Players:\n";
        auto topPlayers = team.getTopPlayers(11);
        for (const auto& player : topPlayers)
            std::cout << "  - " << player.getName() << std::endl;
    }
}

bool TournamentManager::isFinalPlayed() const {
    return finalPlayed;
}

void TournamentManager::resetTournament() {
    matches.clear();
    playedMatches.clear();
    matchResults.clear();
    pointsTable.clear();
    finalPlayed = false;
}