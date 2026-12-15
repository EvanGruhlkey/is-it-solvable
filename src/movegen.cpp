#include "movegen.hpp"
#include <algorithm>
#include <cmath>

// similar to lichess code
bool isWhite(Piece piece) {
    return piece == Piece::WhiteKing ||
           piece == Piece::WhiteKnight ||
           piece == Piece::WhiteRook;
}

bool isKing(Piece piece) {
    return piece == Piece::WhiteKing ||
           piece == Piece::BlackKing;
}

bool attacks(const Board& board, int from, int to) {
    if (from == to) return false;

    Piece piece = board.squares[from];

    int x1 = from % board.width;
    int y1 = from / board.width;

    int x2 = to % board.width;
    int y2 = to / board.width;

    int dx = x2 - x1;
    int dy = y2 - y1;

    int ax = std::abs(dx);
    int ay = std::abs(dy);

    switch (piece) {
        case Piece::WhiteKing:
        case Piece::BlackKing:
            return std::max(ax, ay) == 1;

        case Piece::WhiteKnight:
        case Piece::BlackKnight:
            // Modified knight movement for 1D chess
            if (board.width == 1 || board.height == 1) {
                return ax + ay == 2;
            }

            return (ax == 1 && ay == 2) ||
                   (ax == 2 && ay == 1);

        case Piece::WhiteRook:
        case Piece::BlackRook: {
            if (dx != 0 && dy != 0) return false;

            int sx = (dx > 0) - (dx < 0);
            int sy = (dy > 0) - (dy < 0);

            int x = x1 + sx;
            int y = y1 + sy;

            // Check for pieces blocking the rook
            while (x != x2 || y != y2) {
                int index = y * board.width + x;

                if (board.squares[index] != Piece::Empty) {
                    return false;
                }

                x += sx;
                y += sy;
            }

            return true;
        }

        default:
            return false;
    }
}

bool inCheck(const Board& board, bool white) {
    Piece king = white ? Piece::WhiteKing
                       : Piece::BlackKing;

    int kingSquare = -1;

    for (int i = 0; i < board.squares.size(); i++) {
        if (board.squares[i] == king) {
            kingSquare = i;
            break;
        }
    }

    if (kingSquare == -1) return true;

    for (int i = 0; i < board.squares.size(); i++) {
        Piece piece = board.squares[i];

        if (piece == Piece::Empty ||
            isWhite(piece) == white) {
            continue;
        }

        if (attacks(board, i, kingSquare)) {
            return true;
        }
    }

    return false;
}

Board applyMove(const Board& board, Move move) {
    Board next = board;

    next.squares[move.to] = next.squares[move.from];
    next.squares[move.from] = Piece::Empty;

    next.whiteToMove = !board.whiteToMove;

    return next;
}

std::vector<Move> generateLegalMoves(const Board& board) {
    std::vector<Move> moves;

    int size = board.width * board.height;

    for (int from = 0; from < size; from++) {
        Piece piece = board.squares[from];

        if (piece == Piece::Empty ||
            isWhite(piece) != board.whiteToMove) {
            continue;
        }

        for (int to = 0; to < size; to++) {
            Piece target = board.squares[to];

            // Cannot capture your own pieces
            if (target != Piece::Empty &&
                isWhite(target) == board.whiteToMove) {
                continue;
            }

            // Kings cannot be captured
            if (isKing(target)) continue;

            if (!attacks(board, from, to)) continue;

            Board next = applyMove(board, {from, to});

            // Cannot leave your own king in check
            if (!inCheck(next, board.whiteToMove)) {
                moves.push_back({from, to});
            }
        }
    }

    return moves;
}