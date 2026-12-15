#pragma once

#include "explorer.hpp"
#include <string_view>

enum class Outcome {
    Unknown,
    Win,
    Loss,
    Draw
};

struct Solution {
    std::vector<Outcome> outcomes;
    std::vector<int> mateDistance;
};

Solution solveGraph(const Explorer& explorer);

std::string_view outcomeName(
    Outcome outcome,
    bool whiteToMove
);