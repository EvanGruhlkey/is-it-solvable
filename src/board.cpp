#include "board.hpp"
#include <iostream>
#include <stdexcept>

constexpr std::string_view symbols = ".KNRknr";

Board createBoard(int width, int height,
                  std::string_view position) {
    Board board{width, height, {}, true};

    if (width <= 0 || height <= 0 ||
        position.size() != static_cast<size_t>(width) * height) {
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

    for (int rank = board.height - 1; rank >= 0; --rank) {
        for (int file = 0; file < board.width; ++file) {
            const Piece piece = board.squares[board.index(file, rank)];
            std::cout << "[" << symbols[static_cast<int>(piece)] << "]";
        }
        std::cout << "\n";
    }
}
