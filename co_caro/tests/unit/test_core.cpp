#include "core/ai.h"
#include "core/board.h"
#include "core/constants.h"
#include "core/match_manager.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

int gTestsRun = 0;
int gTestsFailed = 0;

void check(bool condition, const std::string& expr, int line) {
    if (!condition) {
        std::ostringstream oss;
        oss << "Assertion failed at line " << line << ": " << expr;
        throw std::runtime_error(oss.str());
    }
}

#define CHECK(expr) check((expr), #expr, __LINE__)

template <typename Fn>
void runTest(const std::string& name, Fn fn) {
    ++gTestsRun;
    try {
        fn();
        std::cout << "[PASS] " << name << "\n";
    } catch (const std::exception& ex) {
        ++gTestsFailed;
        std::cerr << "[FAIL] " << name << " -> " << ex.what() << "\n";
    }
}

void testBoardInitialAndPlacement() {
    Board board;
    CHECK(!board.isFull());
    CHECK(board.countPieces(-1) == 0);
    CHECK(board.countPieces(1) == 0);

    CHECK(board.placePiece(0, 0, -1));
    CHECK(board.getCell(0, 0) == -1);
    CHECK(!board.placePiece(0, 0, 1));
    CHECK(board.getCell(0, 0) == -1);

    CHECK(!board.placePiece(-1, 0, -1));
    CHECK(!board.placePiece(0, BOARD_SIZE, 1));
    CHECK(board.getCell(-1, 0) == 0);
    CHECK(board.getCell(BOARD_SIZE, BOARD_SIZE) == 0);

    CHECK(board.countPieces(-1) == 1);
    board.reset();
    CHECK(board.countPieces(-1) == 0);
}

void testBoardWinDirections() {
    int r1 = -1, c1 = -1, r2 = -1, c2 = -1;

    // 4 in a row must not win
    {
        Board board;
        for (int c = 2; c <= 5; ++c) {
            CHECK(board.placePiece(4, c, -1));
        }
        CHECK(board.checkWinCondition(4, 5, r1, c1, r2, c2) == 2);
    }

    // Horizontal 5 in a row
    {
        Board board;
        for (int c = 2; c <= 6; ++c) {
            CHECK(board.placePiece(4, c, -1));
        }
        CHECK(board.checkWinCondition(4, 4, r1, c1, r2, c2) == -1);
        CHECK(r1 == 4 && c1 == 2 && r2 == 4 && c2 == 6);
    }

    // Vertical 5 in a row
    {
        Board board;
        for (int r = 1; r <= 5; ++r) {
            CHECK(board.placePiece(r, 7, 1));
        }
        CHECK(board.checkWinCondition(3, 7, r1, c1, r2, c2) == 1);
        CHECK(r1 == 1 && c1 == 7 && r2 == 5 && c2 == 7);
    }

    // Main diagonal 5 in a row
    {
        Board board;
        for (int k = 0; k < 5; ++k) {
            CHECK(board.placePiece(2 + k, 3 + k, -1));
        }
        CHECK(board.checkWinCondition(4, 5, r1, c1, r2, c2) == -1);
        CHECK(r1 == 2 && c1 == 3 && r2 == 6 && c2 == 7);
    }

    // Anti-diagonal 5 in a row
    {
        Board board;
        for (int k = 0; k < 5; ++k) {
            CHECK(board.placePiece(2 + k, 8 - k, 1));
        }
        CHECK(board.checkWinCondition(4, 6, r1, c1, r2, c2) == 1);
        CHECK(r1 == 2 && c1 == 8 && r2 == 6 && c2 == 4);
    }
}

void testBoardIsFull() {
    Board board;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            board.setCell(r, c, ((r + c) % 2 == 0) ? -1 : 1);
        }
    }
    CHECK(board.isFull());
    CHECK(board.countPieces(-1) + board.countPieces(1) == BOARD_SIZE * BOARD_SIZE);
}

void testAIEmptyAndValidMoves() {
    std::srand(42);
    Board board;

    auto firstMove = AI::getComputerMove(board, 2);
    CHECK(firstMove.first == BOARD_SIZE / 2 && firstMove.second == BOARD_SIZE / 2);

    board.placePiece(5, 5, -1);
    for (int diff = 0; diff <= 3; ++diff) {
        auto move = AI::getComputerMove(board, diff);
        CHECK(move.first >= 0 && move.first < BOARD_SIZE);
        CHECK(move.second >= 0 && move.second < BOARD_SIZE);
        CHECK(board.getCell(move.first, move.second) == 0);
    }
}

void testAIWinningAndBlockingAndFullBoard() {
    // AI takes immediate winning 5th stone
    {
        Board board;
        for (int c = 3; c <= 6; ++c) {
            board.placePiece(6, c, 1);
        }
        board.placePiece(6, 2, -1);  // block left end so right end (6,7) is the winning move
        auto move = AI::getComputerMove(board, 2);
        CHECK(move.first == 6 && move.second == 7);
    }

    // AI blocks opponent's immediate 4-in-a-row threat
    {
        Board board;
        for (int r = 2; r <= 5; ++r) {
            board.placePiece(r, 4, -1);
        }
        board.placePiece(1, 4, 1);  // top blocked, only (6,4) remains open
        auto move = AI::getComputerMove(board, 3);
        CHECK(move.first == 6 && move.second == 4);
    }

    // Full board returns (-1, -1)
    {
        Board board;
        for (int r = 0; r < BOARD_SIZE; ++r) {
            for (int c = 0; c < BOARD_SIZE; ++c) {
                board.setCell(r, c, 1);
            }
        }
        auto move = AI::getComputerMove(board, 3);
        CHECK(move.first == -1 && move.second == -1);
    }
}

void testMatchManagerAndPersistence() {
    MatchManager mm;
    CHECK(mm.getFormat() == MatchFormat::BO1);
    CHECK(mm.getWinsNeeded() == 1);
    CHECK(mm.getSeriesWinner() == 2);

    mm.cycleFormat();
    CHECK(mm.getFormat() == MatchFormat::BO3);
    CHECK(mm.getWinsNeeded() == 2);

    mm.addScoreX();
    CHECK(mm.getSeriesWinner() == 2);
    mm.addScoreX();
    CHECK(mm.getSeriesWinner() == -1);

    mm.cycleFormat();
    CHECK(mm.getFormat() == MatchFormat::BO5);
    CHECK(mm.getWinsNeeded() == 3);
    mm.resetSeries();
    CHECK(mm.getScoreX() == 0 && mm.getScoreO() == 0);
    mm.addScoreO();
    mm.addScoreO();
    mm.addScoreO();
    CHECK(mm.getSeriesWinner() == 1);

    const std::filesystem::path tempPath =
        std::filesystem::temp_directory_path() / "co_caro_match_manager_test.dat";
    {
        std::ofstream out(tempPath);
        CHECK(out.is_open());
        mm.save(out);
    }

    MatchManager loaded;
    {
        std::ifstream in(tempPath);
        CHECK(in.is_open());
        loaded.load(in);
    }
    std::error_code ec;
    std::filesystem::remove(tempPath, ec);

    CHECK(loaded.getFormat() == MatchFormat::BO5);
    CHECK(loaded.getScoreX() == 0);
    CHECK(loaded.getScoreO() == 3);
    CHECK(loaded.getWinsNeeded() == 3);
    CHECK(loaded.getSeriesWinner() == 1);
}

}  // namespace

int main() {
    runTest("Board initial state and placement", testBoardInitialAndPlacement);
    runTest("Board win detection across all 4 directions", testBoardWinDirections);
    runTest("Board full detection", testBoardIsFull);
    runTest("AI empty board and valid moves per difficulty", testAIEmptyAndValidMoves);
    runTest("AI winning, blocking, and full board", testAIWinningAndBlockingAndFullBoard);
    runTest("MatchManager series rules and save/load", testMatchManagerAndPersistence);

    std::cout << "\nSummary: " << (gTestsRun - gTestsFailed) << "/" << gTestsRun
              << " tests passed.\n";
    return gTestsFailed == 0 ? 0 : 1;
}
