#include "board.hpp"
#include "visualizer.hpp"

int main() {
    std::vector<Board> boards = {
        createBoard(1, 9, "KNR...rnk"),
        createBoard(1, 10, "KNR....rnk"),
        createBoard(1, 11, "KNR.....rnk"),
        createBoard(2, 3, "KR..kr"),
        createBoard(3, 3, "NRK...nrk"),
        createBoard(3, 4, "NRK......nrk")
    };

    runVisualizer(boards);

    return 0;
}