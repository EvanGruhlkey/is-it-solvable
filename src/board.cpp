#include "board.hpp"
#include <iostream>
#include <stdexcept>

constexpr std::string_view symbols = ".KNRknr";

Board createBoard(int width, int height,
                  std::string_view position) {
    Board board{width, height, {}, true};

    if (position.size() != width * height) {
        throw std::invalid_argument("Invalid board size");
    }

    for (char symbol : position) {
        size_t index = symbols.find(symbol);

        if (index == std::string_view::npos) {
            throw std::invalid_argument("Invalid piece");
        }

        board.squares.push_back(static_cast<Piece>(index));
    }

    return board;
}

void printBoard(const Board& board) {
    std::cout << "\nBoard: " << board.width
              << "x" << board.height << "\n";

    for (int y = board.height - 1; y >= 0; y--) {
        for (int x = 0; x < board.width; x++) {

            int index = y * board.width + x;
            Piece piece = board.squares[index];

            std::cout << "["
                      << symbols[static_cast<int>(piece)]
                      << "]";
        }

        std::cout << "\n";
    }
}