#pragma once
#include <string>

void showIntroMessage();
int getValidatedInteger(const std::string& prompt, int minValue, int maxValue);
int getValidatedChoice(int minOption, int maxOption);
std::string getSimpleInput(const std::string& prompt);
void clearScreen();
int getRandomScore(int overs);