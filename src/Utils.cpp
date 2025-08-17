#include "Utils.hpp"
#include <iostream>
#include <limits>
#include <random>
using namespace std;
void showIntroMessage() {
    cout << endl;
    cout << "=========== IAV - CRICKET TOURNAMENT ===========" << endl;
    cout << endl;
    cout << "Welcome to the IAV Cricket Simulator!" << endl;
    cout << endl;
    cout << "Games are simulated, so random runs will be generated." << endl;
    cout << "The team with the highest score wins each match." << endl;
    cout << "1 match win = 2 points." << endl;
    cout << "If match is tied, both teams get 1 point." << endl;
    cout << "If two teams have equal points, the team with" << endl;
    cout << "the highest total score will qualify for the final." << endl;
    cout << endl;
    cout << "Instructions:" << endl;
    cout << "1. Enter number of teams" << endl;
    cout << "2. Enter number of players per team" << endl;
    cout << "3. Enter number of overs" << endl;
    cout << "4. Enter name for each team" << endl;
    cout << "5. Enter name for each player in every team" << endl;
    cout << endl;
    cout << "Tournament matches are scheduled randomly" << endl;
    cout << "so that each team plays the same number of matches." << endl;
    cout << endl;
    cout << "Menu Options:" << endl;
    cout << "1. Show Scoreboard - Displays match results, points table, and top players" << endl;
    cout << "2. Show Teams and Players - Lists all teams and their players" << endl;
    cout << "3. Play Next Match / Final / Restart" << endl;
    cout << "4. Simulate Remaining Matches" << endl;
    cout << "0. Exit - Ends the program" << endl;
    cout << endl;
    cout << "================ TOURNAMENT START ================" << endl;
    cout << endl;
}

int getValidatedInteger(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        else {
            cout << "Invalid input. Please enter a valid number >= " << minValue << " and <= " << maxValue << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int getValidatedChoice(int minOption, int maxOption) {
    int choice;
    while (true) {
        std::cout << "Enter your choice: ";
        if (std::cin >> choice) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice >= minOption && choice <= maxOption) {
                return choice;
            }
            else {
                std::cout << "Invalid choice. Please enter a number between " << minOption << " and " << maxOption << ".\n";
            }
        }
        else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a numeric value.\n";
        }
    }
}

std::string getSimpleInput(const std::string& prompt) {
    std::string input;
    do {
        std::cout << prompt;
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);

        if (input.empty()) {
            std::cout << "Input cannot be empty. Please try again.\n";
        }
    } while (input.empty());

    return input;
}



void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int getRandomScore(int overs) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, overs * 10);
    return dis(gen);
}