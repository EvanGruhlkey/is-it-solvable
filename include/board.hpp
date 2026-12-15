#pragma once

#include <cstdint>
#include <vector>
#include <string_view>

enum class Piece : uint8_t {
    Empty,
    WhiteKing,
    WhiteKnight,
    WhiteRook,
    BlackKing,
    BlackKnight,
    BlackRook
};

struct Board {
    int width;   // Files, left to right from a
    int height;  // Ranks, bottom to top from 1
    std::vector<Piece> squares;
    bool whiteToMove = true;

    // Zero-based coordinates. a1 is the first stored square.
    int index(int file, int rank) const { return rank * width + file; }
    int screenRow(int rank) const { return height - 1 - rank; }
};

Board createBoard(int width, int height,
                  std::string_view position);

void printBoard(const Board& board);
