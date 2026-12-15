#include "board.hpp"
#include "explorer.hpp"
#include <iostream>

int main() {
    Board board = createBoard(1, 8, "KNR..rnk");

    printBoard(board);

    Explorer explorer(board);

    while (explorer.step()) {}

    std::cout << "Positions discovered: "
              << explorer.positions.size() << "\n";

    std::cout << "Positions expanded: "
              << explorer.expanded << "\n";

    std::cout << "Complete: "
              << (explorer.finished() ? "Yes" : "No")
              << "\n";

    return 0;
}