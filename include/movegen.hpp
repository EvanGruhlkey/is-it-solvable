#pragma once

#include "board.hpp"

struct Move {
    int from;
    int to;
};

bool inCheck(const Board& board, bool white);

Board applyMove(const Board& board, Move move);

std::vector<Move> generateLegalMoves(const Board& board);