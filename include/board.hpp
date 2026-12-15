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
    int width;
    int height;
    std::vector<Piece> squares;
    bool whiteToMove = true;
};

Board createBoard(int width, int height,
                  std::string_view position);

void printBoard(const Board& board);