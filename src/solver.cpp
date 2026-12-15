#include "solver.hpp"
#include "movegen.hpp"

#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>

Solution solveGraph(const Explorer& explorer) {
    if (!explorer.finished() ||
        explorer.edges.size() != explorer.positions.size()) {
        throw std::invalid_argument("Cannot solve an incomplete graph");
    }

    const size_t n = explorer.positions.size();

    Solution result{
        std::vector<Outcome>(n, Outcome::Unknown),
        std::vector<int>(n, -1)
    };

    std::vector<std::vector<size_t>> parents(n);
    std::vector<size_t> remaining(n);
    std::vector<int> longestChild(n, 0);

    using Entry = std::pair<int, size_t>;

    std::priority_queue<
        Entry,
        std::vector<Entry>,
        std::greater<Entry>
    > queue;

    // Build reverse edges and find terminal positions.
    for (size_t i = 0; i < n; i++) {
        remaining[i] = explorer.edges[i].size();

        for (size_t child : explorer.edges[i]) {
            parents[child].push_back(i);
        }

        if (remaining[i] == 0) {
            const Board& board = explorer.positions[i];

            if (inCheck(board, board.whiteToMove)) {
                result.outcomes[i] = Outcome::Loss;
                result.mateDistance[i] = 0;

                queue.push({0, i});
            } else {
                result.outcomes[i] = Outcome::Draw;
            }
        }
    }

    // Propagate known outcomes backward.
    while (!queue.empty()) {
        auto [distance, id] = queue.top();
        queue.pop();

        for (size_t parent : parents[id]) {
            if (result.outcomes[parent] != Outcome::Unknown) {
                continue;
            }

            // A move to an opponent's loss guarantees a win.
            if (result.outcomes[id] == Outcome::Loss) {
                result.outcomes[parent] = Outcome::Win;

                result.mateDistance[parent] = distance + 1;

                queue.push({distance + 1, parent});
            }

            // Every move leading to an opponent's win is a loss.
            else if (result.outcomes[id] == Outcome::Win) {
                remaining[parent]--;

                longestChild[parent] =
                    std::max(longestChild[parent], distance);

                if (remaining[parent] == 0) {
                    result.outcomes[parent] = Outcome::Loss;

                    result.mateDistance[parent] =
                        longestChild[parent] + 1;

                    queue.push({
                        result.mateDistance[parent],
                        parent
                    });
                }
            }
        }
    }

    // Remaining positions cannot be forced into checkmate.
    for (Outcome& outcome : result.outcomes) {
        if (outcome == Outcome::Unknown) {
            outcome = Outcome::Draw;
        }
    }

    return result;
}

std::string_view outcomeName(
    Outcome outcome,
    bool whiteToMove
) {
    switch (outcome) {
        case Outcome::Win:
            return whiteToMove ? "White wins" : "Black wins";

        case Outcome::Loss:
            return whiteToMove ? "Black wins" : "White wins";

        case Outcome::Draw:
            return "Draw";

        default:
            return "Unresolved";
    }
}