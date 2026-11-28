#pragma once

#include "core/constants.h"

class Board {
private:
    int grid[BOARD_SIZE][BOARD_SIZE];

public:
    Board();
    void reset();
    int getCell(int r, int c) const;
    void setCell(int r, int c, int val);
    bool placePiece(int r, int c, int player);

    int checkWinCondition(int r, int c, int& winR1, int& winC1, int& winR2, int& winC2) const;

    bool isFull() const;
    int countPieces(int player) const;
};
