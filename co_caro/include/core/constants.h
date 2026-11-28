#pragma once

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;
constexpr int CELL_SIZE = 40;
constexpr int BOARD_SIZE = 12;

enum class MatchFormat {
    BO1,
    BO3,
    BO5
};

enum class GameState {
    LOADING,
    MENU,
    MODE_SELECT,
    RPS,
    PLAYING,
    SETTINGS,
    GAME_OVER,
    CONFIRM_HOME,
    INPUT_SAVE,
    INPUT_LOAD,
    HELP,
    INPUT_NAME,
    CONFIRM_OVERWRITE
};
