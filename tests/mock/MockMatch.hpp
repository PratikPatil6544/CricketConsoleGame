#pragma once
#include "Match.hpp"
#include <gmock/gmock.h>

class MockMatch : public Match {
public:
    MockMatch(Team& t1, Team& t2, int overs) : Match(t1, t2, overs) {}

    MOCK_METHOD(void, simulate, (), (override));
    MOCK_METHOD(bool, isMatchTied, (), (const, override));
    MOCK_METHOD(std::string, getMatchInfo, (), (const, override));
    MOCK_METHOD(Team*, getWinner, (), (const, override));
};