#include "core/board.h"

Board::Board() {
    reset();
}

void Board::reset() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

int Board::getCell(int r, int c) const {
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) {
        return 0;
    }
    return grid[r][c];
}

void Board::setCell(int r, int c, int val) {
    if (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
        grid[r][c] = val;
    }
}

bool Board::placePiece(int r, int c, int player) {
    if (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && grid[r][c] == 0) {
        grid[r][c] = player;
        return true;
    }
    return false;
}

int Board::checkWinCondition(int r, int c, int& winR1, int& winC1, int& winR2, int& winC2) const {
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) {
        return 2;
    }
    int currentStone = grid[r][c];
    if (currentStone == 0) {
        return 2;
    }

    int dR[] = {0, 1, 1, 1};
    int dC[] = {1, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        int count = 1;
        int startR = r;
        int startC = c;
        int endR = r;
        int endC = c;

        for (int step = 1; step < 5; step++) {
            int nR = r + dR[i] * step;
            int nC = c + dC[i] * step;
            if (nR >= 0 && nR < BOARD_SIZE && nC >= 0 && nC < BOARD_SIZE &&
                grid[nR][nC] == currentStone) {
                count++;
                endR = nR;
                endC = nC;
            } else {
                break;
            }
        }

        for (int step = 1; step < 5; step++) {
            int nR = r - dR[i] * step;
            int nC = c - dC[i] * step;
            if (nR >= 0 && nR < BOARD_SIZE && nC >= 0 && nC < BOARD_SIZE &&
                grid[nR][nC] == currentStone) {
                count++;
                startR = nR;
                startC = nC;
            } else {
                break;
            }
        }

        if (count >= 5) {
            winR1 = startR;
            winC1 = startC;
            winR2 = endR;
            winC2 = endC;
            return currentStone;
        }
    }
    return 2;
}

bool Board::isFull() const {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (grid[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

int Board::countPieces(int player) const {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (grid[i][j] == player) {
                count++;
            }
        }
    }
    return count;
}
