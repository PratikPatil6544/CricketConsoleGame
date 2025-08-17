#pragma once
#include "Player.hpp"
#include <gmock/gmock.h>

class MockPlayer : public Player {
public:
    MOCK_METHOD(void, play, (int), ());
    MOCK_METHOD(int, getRuns, (), (const));
    MOCK_METHOD(std::string, getName, (), (const));
};