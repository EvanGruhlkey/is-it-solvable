#include "explorer.hpp"
#include "movegen.hpp"

constexpr size_t MAX_STATES = 1000000;

std::string stateKey(const Board& board) {
    std::string key;

    for (Piece piece : board.squares) {
        key.push_back(static_cast<char>(piece));
    }

    key.push_back(board.whiteToMove ? 1 : 0);

    return key;
}

Explorer::Explorer(const Board& start) {
    positions.push_back(start);
    seen[stateKey(start)] = 0;
}

bool Explorer::finished() const {
    return !limitReached && expanded == positions.size();
}

bool Explorer::step() {
    if (finished() || limitReached) {
        return false;
    }

    Board current = positions[expanded];

    auto moves = generateLegalMoves(current);

    std::vector<size_t> children;

    for (const Move& move : moves) {
        Board next = applyMove(current, move);

        std::string key = stateKey(next);

        auto it = seen.find(key);

        if (it == seen.end()) {
            if (positions.size() >= MAX_STATES) {
                limitReached = true;
                return false;
            }

            size_t id = positions.size();

            seen[key] = id;
            positions.push_back(next);
            children.push_back(id);
        } else {
            children.push_back(it->second);
        }
    }

    edges.push_back(children);
    expanded++;

    return true;
}