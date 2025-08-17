#pragma once
#include "Match.hpp"
#include "NormalMatch.hpp"
#include "FinalMatch.hpp"
#include <memory>
#include <stdexcept>

enum class MatchType { Normal, Final };

class MatchFactory {
public:
    static std::shared_ptr<Match> createMatch(MatchType type, Team& t1, Team& t2, int overs) {
        switch (type) {
        case MatchType::Normal:
            return std::make_shared<NormalMatch>(t1, t2, overs);
        case MatchType::Final:
            return std::make_shared<FinalMatch>(t1, t2, overs);
        default:
            throw std::invalid_argument("Unknown match type");
        }
    }
};