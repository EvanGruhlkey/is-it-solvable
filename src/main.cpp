#include "board.hpp"

int main() {
    printBoard(createBoard(1, 3, "K.k"));
    printBoard(createBoard(1, 4, "KRrk"));
    printBoard(createBoard(1, 5, "KR.rk"));
    printBoard(createBoard(1, 6, "KNRrnk"));
    printBoard(createBoard(1, 7, "KNR.rnk"));
    printBoard(createBoard(1, 8, "KNR..rnk"));

    printBoard(createBoard(2, 3, "KR..kr"));
    printBoard(createBoard(3, 3, "NRK...nrk"));
    printBoard(createBoard(3, 4, "NRK......nrk"));

    return 0;
}