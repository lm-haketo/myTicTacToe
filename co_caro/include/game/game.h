#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <utility>
#include <vector>

#include "core/board.h"
#include "core/constants.h"
#include "core/match_manager.h"
#include "ui/button.h"
#include "ui/help_screen.h"

class Game {
private:
    sf::RenderWindow window;
    GameState currentState;
    GameState previousState;
    GameState rootState;
    GameState returnToState;
    Board board;
    MatchManager match;
    std::vector<std::pair<int, int>> moveHistory;

    bool isPlayerTurn;
    bool isPvP;
    int winner;

    int winR1, winC1, winR2, winC2;
    int kbCursorRow;
    int kbCursorCol;

    int rpsPlayerChoice;
    int rpsBotChoice;
    bool needsToPickTurn;
    sf::Sprite sprRPSPlayerChoice;
    sf::Sprite sprRPSBotChoice;
    std::string rpsMessage;
    sf::Clock rpsClock;

    float playTimeSeconds;
    float turnTimerSeconds;
    float displayTurnTimer;
    float botThinkingTimer;
    float botThinkingTarget;
    float messageTimer;

    sf::Clock playClock;
    sf::Clock deltaClock;
    float winAnimTimer;

    float bgFadeAlpha;
    float btnFadeAlpha;

    int aiDifficulty;
    bool isDarkTheme;
    bool isMusicOn;

    int undoCountX;
    int undoCountO;

    float hintTimer;
    int hintRow;
    int hintCol;

    std::vector<Button> btnSaveList;
    std::vector<std::string> saveFilenames;

    ImageButton btnAddNew;
    ImageButton btnConfirmOverwriteYes;
    ImageButton btnConfirmOverwriteNo;
    ImageButton btnConfirmSaveYes;
    ImageButton btnConfirmSaveNo;
    ImageButton btnConfirmCancel;

    std::string currentInputName;
    std::string selectedFilename;
    sf::Text fileInputText;

    sf::Texture texSwitchOn, texSwitchOff;
    sf::Texture texThemeDark, texThemeLight;

    sf::Texture texDiffEasyNorm, texDiffEasyHover;
    sf::Texture texDiffNormalNorm, texDiffNormalHover;
    sf::Texture texDiffHardNorm, texDiffHardHover;
    sf::Texture texDiffHardcoreNorm, texDiffHardcoreHover;

    sf::Texture texRPSRockNorm, texRPSRockHover;
    sf::Texture texRPSScissorsNorm, texRPSScissorsHover;
    sf::Texture texRPSPaperNorm, texRPSPaperHover;

    sf::Texture texBgMenuDark, texBgMenuLight;
    sf::Texture texBgModeDark, texBgModeLight;
    sf::Texture texBgGameLight, texBgGameDark;

    sf::Sprite sprBgMenuDark, sprBgMenuLight;
    sf::Sprite sprBgModeDark, sprBgModeLight;
    sf::Sprite sprBgGameLight, sprBgGameDark;

    sf::Texture texLongEmptyNorm, texLongEmptyHover;
    sf::Texture texSquareEmptyNorm, texSquareEmptyHover;
    sf::Texture texExitNorm, texExitHover;

    sf::Texture texLessLongEmptyNorm, texLessLongEmptyHover;

    sf::Texture texLogoPlay, texLogoSingle, texLogoMulti, texLogoBack, texLogoSetting;
    sf::Texture texLogoHelp, texLogoHint, texLogoHome, texLogoUndo, texLogoSave;
    sf::Texture texLogoQuestion, texLogoMusicOn, texLogoMusicOff;

    ImageButton btnSpritePlay, btnSpriteSettings, btnSpriteHelp, btnSpriteExit;
    ImageButton btnSpritePvP, btnSpritePvE, btnSpriteLoad;
    ImageButton btnSpriteGoSave, btnSpriteGoAgain, btnSpriteGoHome;
    ImageButton btnSpriteSetLoad, btnSpriteSetExit;

    ImageButton btnSetFormat;
    ImageButton btnSetDiff;
    ImageButton btnRPSRock, btnRPSScissors, btnRPSPaper;
    ImageButton btnPickX, btnPickO;

    sf::Texture texVicTitle, texVicCup, texVicLeaf, texVicFireworkRed, texVicFireworkBlue, texVicFireworkGreen, texVicPhao;
    sf::Texture texVicConfetti, texVicStar, texVicShine;
    sf::Sprite sprVicTitle, sprVicCup, sprVicLeaf, sprVicFireworkRed, sprVicFireworkBlue, sprVicFireworkGreen, sprVicPhao;
    sf::Sprite sprVicConfetti, sprVicStar, sprVicShine;

    sf::Texture texGoTitle, texGoSkull, texGoSkull2, texGoShield, texGoBroken, texGoDust, texGoSad, texGoStar, texGoOrange, texGoFirework;
    sf::Texture texGoCoin, texGoHead, texGoLeaf;
    sf::Sprite sprGoTitle, sprGoSkull, sprGoShield, sprGoBroken, sprGoDust, sprGoSadStar, sprGoFirework;
    sf::Sprite sprGoCoin, sprGoHead, sprGoLeaf;

    sf::Color colorBg, colorGrid, colorText;

    sf::Clock loadingClock;
    std::string messageBuffer;

    sf::Font font;
    sf::Font pixelFont;
    sf::Text titleText, statusText, loadingText, overlayText;
    sf::Text textXCount, textOCount, textTimer, textTurnTimer;
    sf::Text textScoreX, textScoreO, textMatchFormat;

    sf::Text labelFormat, labelTheme, labelDiff, labelMusic;
    sf::RectangleShape settingsBox;

    sf::Text textUndoX, textUndoO;

    ToggleSwitch musicToggle;
    ToggleSwitch themeToggle;

    SquareIconButton btnIconHome;
    SquareIconButton btnIconSettings;
    SquareIconButton btnIconBack;
    SquareIconButton btnIconUndo;
    SquareIconButton btnIconHint;
    SquareIconButton btnIconHelp;
    SquareIconButton btnIconMusic;

    HelpScreen helpScreen;
    sf::SoundBuffer clickBuffer, winBuffer, loseBuffer;
    sf::Sound sound;
    sf::Music bgMusic;

    void loadAssets();
    void initUI();
    void updateTheme();
    void updateSettingsUI();
    void refreshSaveList();

    void resetMatch();
    void saveGameToFile(const std::string& filename);
    void loadGameFromFile(const std::string& filename);
    void undoMove();

    void handleInput();
    void update();
    void render();

    void drawLoading();
    void drawMenu();
    void drawSettings();
    void drawModeSelect();
    void drawRPS();
    void drawBoard();
    void drawOverlay(const std::string& mainText, const std::string& subText);

public:
    Game();
    void run();
};
