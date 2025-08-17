#include "TournamentManager.hpp"
#include "Utils.hpp"
#include "Logger.hpp"
#include <string>
#include <vector>
#include <iostream>

using namespace std;

void showMenu(bool allPlayed, bool finalPlayed, const string& winnerName) {
    cout << endl << "------------------ MENU ------------------" << endl;

    if (finalPlayed && !winnerName.empty()) {
        cout << ">>> Tournament Winner: " << winnerName << " <<<" << endl;
        Logger::getInstance().log("Tournament Winner: " + winnerName);
    }

    cout << "1. Show Scoreboard" << endl;
    cout << "2. Show Teams and Players" << endl;

    if (!allPlayed) {
        cout << "3. Play Next Match" << endl;
        cout << "4. Simulate Remaining Matches" << endl;
    }
    else if (!finalPlayed) {
        cout << "3. Play Final Match of the Tournament" << endl;
    }
    else {
        cout << "3. Start New Tournament" << endl;
    }

    cout << "0. Exit" << endl;
    cout << "------------------------------------------" << endl;
}

void setupTournament(std::vector<Team>& teams, int& overs) {
    Logger::getInstance().log("Starting tournament setup...");
    int numTeams = getValidatedInteger("Enter number of teams: ", 2, 20);
    int numPlayers = getValidatedInteger("Enter number of players per team: ", 1, 11);
    overs = getValidatedInteger("Enter number of overs: ", 1, 50);

    Logger::getInstance().log("Number of teams: " + to_string(numTeams));
    Logger::getInstance().log("Players per team: " + to_string(numPlayers));
    Logger::getInstance().log("Overs per match: " + to_string(overs));

    teams.clear();
    for (int i = 0; i < numTeams; ++i) {
        std::string teamName = getSimpleInput("\nEnter name for Team " + std::to_string(i + 1) + ": ");
        std::vector<std::string> playerNames;

        for (int j = 0; j < numPlayers; ++j) {
            std::string playerName = getSimpleInput("  Enter name for Player " + std::to_string(j + 1) + ": ");
            playerNames.push_back(playerName);
        }

        teams.emplace_back(teamName, playerNames);
        Logger::getInstance().log("Team added: " + teamName);
    }

    std::cout << "\n Tournament setup complete with " << numTeams << " teams and " << overs << " overs per match.\n";
    Logger::getInstance().log("Tournament setup complete.");
}

int main() {
    showIntroMessage();
    Logger::getInstance().log("Tournament Simulator started.");

    std::vector<Team> teams;
    int overs;
    setupTournament(teams, overs);
    TournamentManager manager(teams, overs);
    Logger::getInstance().log("TournamentManager initialized.");

    int choice;
    do {
        std::string winnerName = manager.isFinalPlayed() ? manager.getTournamentWinnerName() : "";
        showMenu(manager.allMatchesPlayed(), manager.isFinalPlayed(), winnerName);

        choice = getValidatedChoice(0, 4);
        Logger::getInstance().log("User selected option: " + to_string(choice));

        switch (choice) {
        case 1:
            Logger::getInstance().log("Action: Show Scoreboard");
            manager.showScoreboard();
            break;
        case 2:
            Logger::getInstance().log("Action: Show Teams and Players");
            manager.showTeams();
            break;
        case 3:
            if (!manager.allMatchesPlayed()) {
                Logger::getInstance().log("Action: Play Next Match");
                manager.playNextMatch();
            }
            else if (!manager.isFinalPlayed()) {
                Logger::getInstance().log("Action: Play Final Match");
                manager.playFinalMatch();
            }
            else {
                Logger::getInstance().log("Action: Start New Tournament");
                clearScreen();
                showIntroMessage();
                manager.resetTournament();
                setupTournament(teams, overs);
                manager = TournamentManager(teams, overs);
                Logger::getInstance().log("New TournamentManager initialized.");
            }
            break;
        case 4:
            if (!manager.allMatchesPlayed()) {
                Logger::getInstance().log("Action: Simulate Remaining Matches");
                manager.simulateRemainingMatches();
            }
            else {
                Logger::getInstance().log("Invalid Action: Simulate after all matches played");
                std::cout << "Invalid option.\n";
            }
            break;
        case 0:
            Logger::getInstance().log("Action: Exit");
            std::cout << "Exiting Tournament Simulator.\n";
            break;
        }
    } while (choice != 0);

    Logger::getInstance().log("Tournament Simulator exited.");
    return 0;
}
