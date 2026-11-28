#pragma once

#include "core/board.h"
#include <utility>

class AI {
private:
    static long evaluateNode(const Board& board, int r, int c, int player);

public:
    static std::pair<int, int> getComputerMove(const Board& board, int difficulty);
};
