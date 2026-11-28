#include "core/ai.h"
#include "core/constants.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <vector>

long AI::evaluateNode(const Board& board, int r, int c, int player) {
    int opponent = (player == 1) ? -1 : 1;
    int dR[] = {0, 1, 1, 1};
    int dC[] = {1, 0, 1, -1};
    long score = 0;

    int centerDist = std::abs(r - BOARD_SIZE / 2) + std::abs(c - BOARD_SIZE / 2);
    score += (BOARD_SIZE * 3 - centerDist) * 15;

    for (int i = 0; i < 4; i++) {
        int oppCount = 0;
        int oppBlocks = 0;
        int botCount = 0;
        int botBlocks = 0;

        for (int dir = -1; dir <= 1; dir += 2) {
            int step = 1;
            while (true) {
                int nR = r + (dR[i] * step * dir);
                int nC = c + (dC[i] * step * dir);
                if (nR >= 0 && nR < BOARD_SIZE && nC >= 0 && nC < BOARD_SIZE) {
                    if (board.getCell(nR, nC) == opponent) {
                        oppCount++;
                    } else {
                        if (board.getCell(nR, nC) != 0) {
                            oppBlocks++;
                        }
                        break;
                    }
                } else {
                    oppBlocks++;
                    break;
                }
                step++;
            }
        }
        for (int dir = -1; dir <= 1; dir += 2) {
            int step = 1;
            while (true) {
                int nR = r + (dR[i] * step * dir);
                int nC = c + (dC[i] * step * dir);
                if (nR >= 0 && nR < BOARD_SIZE && nC >= 0 && nC < BOARD_SIZE) {
                    if (board.getCell(nR, nC) == player) {
                        botCount++;
                    } else {
                        if (board.getCell(nR, nC) != 0) {
                            botBlocks++;
                        }
                        break;
                    }
                } else {
                    botBlocks++;
                    break;
                }
                step++;
            }
        }

        if (botCount >= 4) score += 100000000;
        else if (oppCount >= 4) score += 20000000;
        else if (oppCount == 3 && oppBlocks == 0) score += 5000000;
        else if (botCount == 3 && botBlocks == 0) score += 3000000;
        else if (botCount == 3 && botBlocks > 0) score += 10000;
        else if (oppCount == 3 && oppBlocks > 0) score += 5000;
        else if (oppCount == 2 && oppBlocks == 0) score += 2000;
        else if (botCount == 2 && botBlocks == 0) score += 3000;
        else score += (botCount * 15) + (oppCount * 10);
    }
    return score;
}

std::pair<int, int> AI::getComputerMove(const Board& board, int difficulty) {
    std::vector<std::pair<int, int>> emptyCells;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.getCell(i, j) == 0) {
                emptyCells.push_back({i, j});
            }
        }
    }

    if (emptyCells.empty()) {
        return {-1, -1};
    }

    if (emptyCells.size() == BOARD_SIZE * BOARD_SIZE) {
        return {BOARD_SIZE / 2, BOARD_SIZE / 2};
    }

    if (difficulty == 0) {
        std::size_t idx = static_cast<std::size_t>(std::rand()) % emptyCells.size();
        return emptyCells[idx];
    }

    struct MoveScore {
        int r;
        int c;
        long score;
    };
    std::vector<MoveScore> moves;
    moves.reserve(emptyCells.size());

    for (std::size_t k = 0; k < emptyCells.size(); k++) {
        int r = emptyCells[k].first;
        int c = emptyCells[k].second;
        long currentScore = evaluateNode(board, r, c, 1);

        if (difficulty == 1) {
            currentScore += (std::rand() % 10000) - 5000;
        }

        moves.push_back({r, c, currentScore});
    }

    std::sort(moves.begin(), moves.end(), [](const MoveScore& a, const MoveScore& b) {
        return a.score > b.score;
    });

    if (difficulty == 1 || difficulty == 2) {
        return {moves[0].r, moves[0].c};
    }

    long bestHardcoreScore = -2000000000;
    int bestR = moves[0].r;
    int bestC = moves[0].c;

    int topMoves = std::min(static_cast<int>(moves.size()), 10);
    Board simBoard = board;

    for (int i = 0; i < topMoves; i++) {
        int r = moves[i].r;
        int c = moves[i].c;

        if (moves[i].score > 10000000) {
            return {r, c};
        }

        simBoard.setCell(r, c, 1);

        long oppBestScore = -1;
        for (int orow = 0; orow < BOARD_SIZE; orow++) {
            for (int ocol = 0; ocol < BOARD_SIZE; ocol++) {
                if (simBoard.getCell(orow, ocol) == 0) {
                    long oppScore = evaluateNode(simBoard, orow, ocol, -1);
                    if (oppScore > oppBestScore) {
                        oppBestScore = oppScore;
                    }
                }
            }
        }

        long hardcoreScore = moves[i].score - oppBestScore;

        if (hardcoreScore > bestHardcoreScore) {
            bestHardcoreScore = hardcoreScore;
            bestR = r;
            bestC = c;
        }

        simBoard.setCell(r, c, 0);
    }

    return {bestR, bestC};
}
