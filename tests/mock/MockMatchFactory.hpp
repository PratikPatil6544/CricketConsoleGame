#pragma once
#include "MatchFactory.hpp"
#include <gmock/gmock.h>

class MockMatchFactory {
public:
    MOCK_METHOD(std::shared_ptr<Match>, createMatch, (MatchType, Team&, Team&, int), ());
};