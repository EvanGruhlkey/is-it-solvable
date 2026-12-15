#include "board.hpp"
#include "visualizer.hpp"

int main() {
    std::vector<Board> boards = {
        createBoard(1, 3, "K.k"),
        createBoard(1, 4, "KRrk"),
        createBoard(1, 5, "KR.rk"),
        createBoard(1, 6, "KNRrnk"),
        createBoard(1, 7, "KNR.rnk"),
        createBoard(1, 8, "KNR..rnk"),
        createBoard(1, 9, "KNR...rnk"),
        createBoard(2, 3, "KR..kr"),
        createBoard(3, 3, "NRK...nrk"),
        createBoard(3, 4, "NRK......nrk")
    };

    runVisualizer(boards);

    return 0;
}