#pragma once

#include "board.hpp"
#include <unordered_map>
#include <string>

struct Explorer {
    std::vector<Board> positions;
    std::vector<std::vector<size_t>> edges;

    std::unordered_map<std::string, size_t> seen;

    size_t expanded = 0;
    bool limitReached = false;

    explicit Explorer(const Board& start);

    bool step();
    bool finished() const;
};

std::string stateKey(const Board& board);