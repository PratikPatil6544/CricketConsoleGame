#pragma once
#include <string>

int getRandomScore(int overs);

class Player {
    std::string name;
    int runs;

public:
    Player() : name("Unknown"), runs(0) {}
    Player(std::string name) : name(name), runs(0) {}

    void play(int overs) {
        runs = getRandomScore(overs);
    }

    int getRuns() const { return runs; }
    std::string getName() const { return name; }
};