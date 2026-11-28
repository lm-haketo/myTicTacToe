#include "game/game.h"
#include "core/ai.h"
#include "utils/path_utils.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>

Game::Game()
    : window(sf::VideoMode(1280, 720), "Co Caro", sf::Style::Default),
      currentState(GameState::LOADING),
      previousState(GameState::MENU),
      rootState(GameState::MENU),
      returnToState(GameState::MENU),
      isPlayerTurn(true),
      isPvP(false),
      winner(2),
      winR1(-1),
      winC1(-1),
      winR2(-1),
      winC2(-1),
      kbCursorRow(BOARD_SIZE / 2),
      kbCursorCol(BOARD_SIZE / 2),
      rpsPlayerChoice(0),
      rpsBotChoice(0),
      needsToPickTurn(false),
      playTimeSeconds(0.0f),
      turnTimerSeconds(30.0f),
      displayTurnTimer(30.0f),
      botThinkingTimer(0.0f),
      botThinkingTarget(1.0f),
      messageTimer(0.0f),
      winAnimTimer(0.0f),
      bgFadeAlpha(0.0f),
      btnFadeAlpha(0.0f),
      aiDifficulty(1),
      isDarkTheme(false),
      isMusicOn(true),
      undoCountX(3),
      undoCountO(3),
      hintTimer(0.0f),
      hintRow(-1),
      hintCol(-1) {
    sf::Image gameIcon;
    if (gameIcon.loadFromFile(PathUtils::resolveAsset("assets/logo.png"))) {
        window.setIcon(gameIcon.getSize().x, gameIcon.getSize().y, gameIcon.getPixelsPtr());
    }

    sf::View view(sf::FloatRect(0.0f, 0.0f, 1280.0f, 720.0f));
    view.setCenter(640.0f, 360.0f);
    window.setView(view);

    loadAssets();

    playClock.restart();
    loadingClock.restart();
    updateTheme();
    initUI();
}

void Game::resetMatch() {
    board.reset();
    winner = 2;
    winR1 = -1;
    winC1 = -1;
    winR2 = -1;
    winC2 = -1;
    kbCursorRow = BOARD_SIZE / 2;
    kbCursorCol = BOARD_SIZE / 2;
    playTimeSeconds = 0.0f;
    turnTimerSeconds = 30.0f;
    displayTurnTimer = 30.0f;
    botThinkingTimer = 0.0f;
    winAnimTimer = 0.0f;
    moveHistory.clear();
    undoCountX = 3;
    undoCountO = 3;
    hintTimer = 0.0f;
    needsToPickTurn = false;
    deltaClock.restart();
    playClock.restart();
}

void Game::undoMove() {
    if (moveHistory.empty() || winner != 2) return;
    hintTimer = 0.0f;

    if (isPvP) {
        if (isPlayerTurn) {
            if (undoCountO <= 0) return;
            undoCountO--;
        } else {
            if (undoCountX <= 0) return;
            undoCountX--;
        }
        std::pair<int, int> lastMove = moveHistory.back();
        board.setCell(lastMove.first, lastMove.second, 0);
        moveHistory.pop_back();
        isPlayerTurn = !isPlayerTurn;
        turnTimerSeconds = 30.0f;
        sound.setBuffer(clickBuffer);
        sound.play();
    } else {
        if (!isPlayerTurn) return;

        if (moveHistory.size() >= 2) {
            if (undoCountX <= 0) return;
            undoCountX--;

            std::pair<int, int> botMove = moveHistory.back();
            board.setCell(botMove.first, botMove.second, 0);
            moveHistory.pop_back();

            std::pair<int, int> playerMove = moveHistory.back();
            board.setCell(playerMove.first, playerMove.second, 0);
            moveHistory.pop_back();

            turnTimerSeconds = 30.0f;
            sound.setBuffer(clickBuffer);
            sound.play();
        }
    }
}

void Game::saveGameToFile(const std::string& filename) {
    std::ofstream out(PathUtils::getSaveFilePath(filename));
    if (out.is_open()) {
        out << isPlayerTurn << " " << winner << " " << isPvP << " " << playTimeSeconds << " "
            << turnTimerSeconds << " " << undoCountX << " " << undoCountO << "\n";
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) out << board.getCell(i, j) << " ";
            out << "\n";
        }
        out << winR1 << " " << winC1 << " " << winR2 << " " << winC2 << "\n";
        match.save(out);
        out.close();
        messageBuffer = "Game saved successfully!";
        messageTimer = 2.0f;
    }
}

void Game::loadGameFromFile(const std::string& filename) {
    std::ifstream in(PathUtils::getSaveFilePath(filename));
    if (in.is_open()) {
        in >> isPlayerTurn >> winner >> isPvP >> playTimeSeconds >> turnTimerSeconds >>
            undoCountX >> undoCountO;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                int val = 0;
                in >> val;
                board.setCell(i, j, val);
            }
        }
        in >> winR1 >> winC1 >> winR2 >> winC2;
        match.load(in);
        updateSettingsUI();
        in.close();
        moveHistory.clear();
        hintTimer = 0.0f;
        winAnimTimer = 0.5f;
        playClock.restart();
        if (winner != 2) currentState = GameState::GAME_OVER;
        else currentState = GameState::PLAYING;
    }
}

void Game::run() {
    while (window.isOpen()) {
        handleInput();
        update();
        render();
    }
}

void Game::handleInput() {
    sf::Event event;
    float bOffsetX = (1280.0f - BOARD_SIZE * CELL_SIZE) / 2.0f;
    float bOffsetY = (720.0f - BOARD_SIZE * CELL_SIZE) / 2.0f;

    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();

        if (event.type == sf::Event::TextEntered && currentState == GameState::INPUT_NAME) {
            if (event.text.unicode == 8) {
                if (!currentInputName.empty()) currentInputName.pop_back();
            } else if (event.text.unicode == 13) {
                if (!currentInputName.empty()) {
                    selectedFilename = currentInputName + ".dat";
                    auto it = std::find(saveFilenames.begin(), saveFilenames.end(), selectedFilename);
                    if (it != saveFilenames.end()) {
                        currentState = GameState::CONFIRM_OVERWRITE;
                    } else {
                        std::ofstream out(PathUtils::getSavesManifestPath(), std::ios::app);
                        out << selectedFilename << "\n";
                        out.close();
                        saveGameToFile(selectedFilename);
                        refreshSaveList();
                        if (previousState == GameState::MENU) {
                            btnFadeAlpha = 0.0f;
                            currentState = GameState::MENU;
                        } else if (previousState == GameState::GAME_OVER) {
                            currentState = GameState::GAME_OVER;
                        } else {
                            currentState = GameState::PLAYING;
                        }
                    }
                }
            } else if (event.text.unicode < 128 && event.text.unicode >= 32 &&
                       currentInputName.size() < 20) {
                currentInputName += static_cast<char>(event.text.unicode);
            }
        }

        if (event.type == sf::Event::Resized) {
            float windowRatio = static_cast<float>(event.size.width) / static_cast<float>(event.size.height);
            float viewRatio = 1280.0f / 720.0f;
            float sizeX = 1.0f;
            float sizeY = 1.0f;
            float posX = 0.0f;
            float posY = 0.0f;

            if (windowRatio > viewRatio) {
                sizeX = viewRatio / windowRatio;
                posX = (1.0f - sizeX) / 2.0f;
            } else {
                sizeY = windowRatio / viewRatio;
                posY = (1.0f - sizeY) / 2.0f;
            }

            sf::View view(sf::FloatRect(0.0f, 0.0f, 1280.0f, 720.0f));
            view.setViewport(sf::FloatRect(posX, posY, sizeX, sizeY));
            window.setView(view);
        }

        if (event.type == sf::Event::MouseMoved) {
            int x = event.mouseMove.x;
            int y = event.mouseMove.y;
            if (currentState == GameState::MENU) {
                btnSpritePlay.handleHover(x, y, window);
                btnSpriteSettings.handleHover(x, y, window);
                btnSpriteHelp.handleHover(x, y, window);
                btnSpriteExit.handleHover(x, y, window);
            } else if (currentState == GameState::MODE_SELECT) {
                btnSpritePvP.handleHover(x, y, window);
                btnSpritePvE.handleHover(x, y, window);
                btnSpriteLoad.handleHover(x, y, window);
                btnIconBack.handleHover(x, y, window);
            } else if (currentState == GameState::HELP) {
                helpScreen.handleHover(x, y, window);
                btnIconBack.handleHover(x, y, window);
            } else if (currentState == GameState::SETTINGS) {
                btnSetFormat.handleHover(x, y, window);
                btnSetDiff.handleHover(x, y, window);
                btnIconBack.handleHover(x, y, window);
                if (rootState == GameState::PLAYING) {
                    btnSpriteSetLoad.handleHover(x, y, window);
                    btnSpriteSetExit.handleHover(x, y, window);
                }
            } else if (currentState == GameState::INPUT_SAVE ||
                       currentState == GameState::INPUT_LOAD) {
                btnIconBack.handleHover(x, y, window);
                if (currentState == GameState::INPUT_SAVE) {
                    btnAddNew.handleHover(x, y, window);
                }
                for (auto& btn : btnSaveList) btn.handleHover(x, y, window);
            } else if (currentState == GameState::CONFIRM_OVERWRITE) {
                btnConfirmOverwriteYes.handleHover(x, y, window);
                btnConfirmOverwriteNo.handleHover(x, y, window);
            } else if (currentState == GameState::PLAYING) {
                btnIconHome.handleHover(x, y, window);
                btnIconSettings.handleHover(x, y, window);
                btnIconUndo.handleHover(x, y, window);
                btnIconHint.handleHover(x, y, window);
                btnIconMusic.handleHover(x, y, window);
                btnIconHelp.handleHover(x, y, window);
            } else if (currentState == GameState::CONFIRM_HOME) {
                btnConfirmSaveYes.handleHover(x, y, window);
                btnConfirmSaveNo.handleHover(x, y, window);
                btnConfirmCancel.handleHover(x, y, window);
            } else if (currentState == GameState::GAME_OVER) {
                btnSpriteGoAgain.handleHover(x, y, window);
                btnSpriteGoHome.handleHover(x, y, window);
                btnSpriteGoSave.handleHover(x, y, window);
            } else if (currentState == GameState::RPS) {
                if (needsToPickTurn) {
                    btnPickX.handleHover(x, y, window);
                    btnPickO.handleHover(x, y, window);
                }
                if (rpsPlayerChoice == 0) {
                    btnRPSRock.handleHover(x, y, window);
                    btnRPSScissors.handleHover(x, y, window);
                    btnRPSPaper.handleHover(x, y, window);
                }
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            int x = event.mouseButton.x;
            int y = event.mouseButton.y;

            if (currentState == GameState::INPUT_SAVE || currentState == GameState::INPUT_LOAD) {
                if (btnIconBack.isClicked(x, y, window)) {
                    currentState = previousState;
                    if (currentState == GameState::SETTINGS) previousState = rootState;
                } else if (currentState == GameState::INPUT_SAVE &&
                           btnAddNew.isClicked(x, y, window)) {
                    currentInputName = "";
                    returnToState = currentState;
                    currentState = GameState::INPUT_NAME;
                } else {
                    for (size_t i = 0; i < btnSaveList.size(); i++) {
                        if (btnSaveList[i].isClicked(x, y, window)) {
                            if (saveFilenames[i] == "EMPTY_LIST") {
                                break;
                            } else {
                                selectedFilename = saveFilenames[i];
                                if (currentState == GameState::INPUT_SAVE) {
                                    returnToState = currentState;
                                    currentState = GameState::CONFIRM_OVERWRITE;
                                } else {
                                    loadGameFromFile(selectedFilename);
                                }
                            }
                            break;
                        }
                    }
                }
            } else if (currentState == GameState::CONFIRM_OVERWRITE) {
                if (btnConfirmOverwriteYes.isClicked(x, y, window)) {
                    saveGameToFile(selectedFilename);
                    refreshSaveList();
                    if (previousState == GameState::MENU) {
                        btnFadeAlpha = 0.0f;
                        currentState = GameState::MENU;
                    } else if (previousState == GameState::GAME_OVER) {
                        currentState = GameState::GAME_OVER;
                    } else {
                        currentState = GameState::PLAYING;
                    }
                } else if (btnConfirmOverwriteNo.isClicked(x, y, window)) {
                    currentState = returnToState;
                }
            } else if (currentState == GameState::MENU) {
                if (btnSpritePlay.isClicked(x, y, window)) currentState = GameState::MODE_SELECT;
                if (btnSpriteSettings.isClicked(x, y, window)) {
                    rootState = GameState::MENU;
                    previousState = GameState::MENU;
                    currentState = GameState::SETTINGS;
                }
                if (btnSpriteHelp.isClicked(x, y, window)) {
                    rootState = GameState::MENU;
                    previousState = GameState::MENU;
                    currentState = GameState::HELP;
                }
                if (btnSpriteExit.isClicked(x, y, window)) window.close();
            } else if (currentState == GameState::MODE_SELECT) {
                if (btnSpritePvP.isClicked(x, y, window)) {
                    isPvP = true;
                    match.resetSeries();
                    resetMatch();
                    isPlayerTurn = true;
                    currentState = GameState::PLAYING;
                }
                if (btnSpritePvE.isClicked(x, y, window)) {
                    isPvP = false;
                    match.resetSeries();
                    rpsPlayerChoice = 0;
                    currentState = GameState::RPS;
                }
                if (btnSpriteLoad.isClicked(x, y, window)) {
                    messageBuffer = "";
                    rootState = GameState::MENU;
                    previousState = GameState::MODE_SELECT;
                    currentState = GameState::INPUT_LOAD;
                }
                if (btnIconBack.isClicked(x, y, window)) {
                    currentState = GameState::MENU;
                }
            } else if (currentState == GameState::HELP) {
                if (btnIconBack.isClicked(x, y, window) ||
                    helpScreen.isBackClicked(x, y, window)) {
                    currentState = rootState;
                    previousState = rootState;
                }
            } else if (currentState == GameState::SETTINGS) {
                if (btnIconBack.isClicked(x, y, window)) {
                    currentState = rootState;
                    previousState = rootState;
                    playClock.restart();
                }

                if (musicToggle.isClicked(x, y, window)) {
                    isMusicOn = !isMusicOn;
                    musicToggle.setState(isMusicOn);
                    updateSettingsUI();
                    if (isMusicOn) bgMusic.play();
                    else bgMusic.pause();
                }

                if (themeToggle.isClicked(x, y, window)) {
                    isDarkTheme = !isDarkTheme;
                    themeToggle.setState(isDarkTheme);
                    updateTheme();
                    updateSettingsUI();
                }

                if (btnSetFormat.isClicked(x, y, window)) {
                    match.cycleFormat();
                    updateSettingsUI();
                }
                if (btnSetDiff.isClicked(x, y, window)) {
                    aiDifficulty = (aiDifficulty + 1) % 4;
                    updateSettingsUI();
                }

                if (rootState == GameState::PLAYING) {
                    if (btnSpriteSetLoad.isClicked(x, y, window)) {
                        messageBuffer = "";
                        previousState = GameState::SETTINGS;
                        currentState = GameState::INPUT_LOAD;
                    }
                    if (btnSpriteSetExit.isClicked(x, y, window)) {
                        currentState = GameState::CONFIRM_HOME;
                    }
                }
            } else if (currentState == GameState::GAME_OVER) {
                if (btnSpriteGoAgain.isClicked(x, y, window)) {
                    if (match.getSeriesWinner() != 2) {
                        match.resetSeries();
                        if (!isPvP) {
                            rpsPlayerChoice = 0;
                            currentState = GameState::RPS;
                        } else {
                            resetMatch();
                            isPlayerTurn = true;
                            currentState = GameState::PLAYING;
                        }
                    } else {
                        resetMatch();
                        if (winner == -1) isPlayerTurn = false;
                        else if (winner == 1) isPlayerTurn = true;
                        currentState = GameState::PLAYING;
                    }
                }
                if (btnSpriteGoHome.isClicked(x, y, window)) {
                    btnFadeAlpha = 0.0f;
                    currentState = GameState::MENU;
                }
                if (btnSpriteGoSave.isClicked(x, y, window)) {
                    messageBuffer = "";
                    previousState = GameState::GAME_OVER;
                    currentState = GameState::INPUT_SAVE;
                }
            } else if (currentState == GameState::CONFIRM_HOME) {
                if (btnConfirmSaveYes.isClicked(x, y, window)) {
                    messageBuffer = "";
                    rootState = GameState::MENU;
                    previousState = GameState::MENU;
                    currentState = GameState::INPUT_SAVE;
                } else if (btnConfirmSaveNo.isClicked(x, y, window)) {
                    btnFadeAlpha = 0.0f;
                    currentState = GameState::MENU;
                } else if (btnConfirmCancel.isClicked(x, y, window)) {
                    currentState = GameState::PLAYING;
                    playClock.restart();
                }
            } else if (currentState == GameState::RPS) {
                if (needsToPickTurn) {
                    if (btnPickX.isClicked(x, y, window)) {
                        isPlayerTurn = true;
                        needsToPickTurn = false;
                        rpsMessage = "You chose: YOU FIRST (X)";
                        rpsClock.restart();
                    } else if (btnPickO.isClicked(x, y, window)) {
                        isPlayerTurn = false;
                        needsToPickTurn = false;
                        rpsMessage = "You chose: BOT FIRST (O)";
                        rpsClock.restart();
                    }
                }

                if (rpsPlayerChoice == 0) {
                    int choice = 0;
                    if (btnRPSRock.isClicked(x, y, window)) choice = 1;
                    else if (btnRPSScissors.isClicked(x, y, window)) choice = 2;
                    else if (btnRPSPaper.isClicked(x, y, window)) choice = 3;

                    if (choice != 0) {
                        rpsPlayerChoice = choice;
                        rpsBotChoice = std::rand() % 3 + 1;

                        if (rpsPlayerChoice == 1) sprRPSPlayerChoice.setTexture(texRPSRockNorm);
                        else if (rpsPlayerChoice == 2) sprRPSPlayerChoice.setTexture(texRPSScissorsNorm);
                        else sprRPSPlayerChoice.setTexture(texRPSPaperNorm);

                        if (rpsBotChoice == 1) sprRPSBotChoice.setTexture(texRPSRockNorm);
                        else if (rpsBotChoice == 2) sprRPSBotChoice.setTexture(texRPSScissorsNorm);
                        else sprRPSBotChoice.setTexture(texRPSPaperNorm);

                        sf::FloatRect pB = sprRPSPlayerChoice.getLocalBounds();
                        sprRPSPlayerChoice.setOrigin(pB.width / 2.0f, pB.height / 2.0f);
                        sf::FloatRect bB = sprRPSBotChoice.getLocalBounds();
                        sprRPSBotChoice.setOrigin(bB.width / 2.0f, bB.height / 2.0f);

                        if (rpsPlayerChoice == rpsBotChoice) {
                            rpsMessage = "DRAW! Try again";
                            rpsPlayerChoice = 0;
                        } else if ((rpsPlayerChoice == 1 && rpsBotChoice == 2) ||
                                   (rpsPlayerChoice == 2 && rpsBotChoice == 3) ||
                                   (rpsPlayerChoice == 3 && rpsBotChoice == 1)) {
                            rpsMessage = "YOU WIN! Choose your turn.";
                            needsToPickTurn = true;
                        } else {
                            rpsMessage = "BOT WINS! Bot goes first.";
                            isPlayerTurn = false;
                            needsToPickTurn = false;
                            rpsClock.restart();
                        }
                    }
                }
            } else if (currentState == GameState::PLAYING) {
                if (btnIconHome.isClicked(x, y, window)) {
                    currentState = GameState::CONFIRM_HOME;
                } else if (btnIconSettings.isClicked(x, y, window)) {
                    rootState = GameState::PLAYING;
                    previousState = GameState::PLAYING;
                    currentState = GameState::SETTINGS;
                } else if (btnIconUndo.isClicked(x, y, window)) {
                    undoMove();
                } else if (btnIconHelp.isClicked(x, y, window)) {
                    rootState = GameState::PLAYING;
                    previousState = GameState::PLAYING;
                    currentState = GameState::HELP;
                } else if (btnIconMusic.isClicked(x, y, window)) {
                    isMusicOn = !isMusicOn;
                    musicToggle.setState(isMusicOn);
                    updateSettingsUI();

                    btnIconMusic.setLogoTexture(isMusicOn ? texLogoMusicOn : texLogoMusicOff);
                    if (isMusicOn) bgMusic.play();
                    else bgMusic.pause();
                } else if (btnIconHint.isClicked(x, y, window)) {
                    if (isPlayerTurn && winner == 2) {
                        std::pair<int, int> bestMove = AI::getComputerMove(board, aiDifficulty);
                        if (bestMove.first != -1) {
                            hintRow = bestMove.first;
                            hintCol = bestMove.second;
                            hintTimer = 1.5f;
                        }
                    }
                } else if ((isPvP && !isPlayerTurn) || (!isPvP && isPlayerTurn)) {
                    sf::Vector2f worldPos = window.mapPixelToCoords(sf::Vector2i(x, y));
                    int c = static_cast<int>((worldPos.x - bOffsetX) / static_cast<float>(CELL_SIZE));
                    int r = static_cast<int>((worldPos.y - bOffsetY) / static_cast<float>(CELL_SIZE));

                    if (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
                        if (board.placePiece(r, c, isPlayerTurn ? -1 : 1)) {
                            hintTimer = 0.0f;
                            turnTimerSeconds = 30.0f;
                            moveHistory.push_back({r, c});
                            sound.setBuffer(clickBuffer);
                            sound.play();
                            winner = board.checkWinCondition(r, c, winR1, winC1, winR2, winC2);
                            isPlayerTurn = !isPlayerTurn;

                            if (!isPlayerTurn && !isPvP && winner == 2) {
                                botThinkingTimer = 0.0f;
                                botThinkingTarget = 0.5f + (std::rand() % 100) / 100.0f;
                            }

                            if (winner != 2) {
                                if (!isPvP && winner == 1) sound.setBuffer(loseBuffer);
                                else sound.setBuffer(winBuffer);
                                sound.play();
                                if (winner == -1) match.addScoreX();
                                else if (winner == 1) match.addScoreO();
                                currentState = GameState::GAME_OVER;
                            } else if (board.isFull()) {
                                winner = 0;
                                currentState = GameState::GAME_OVER;
                            }
                        }
                    }
                }
            }
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                if (currentState == GameState::MODE_SELECT) {
                    btnFadeAlpha = 0.0f;
                    currentState = GameState::MENU;
                } else if (currentState == GameState::PLAYING) {
                    rootState = GameState::PLAYING;
                    previousState = GameState::PLAYING;
                    currentState = GameState::SETTINGS;
                } else if (currentState == GameState::SETTINGS) {
                    currentState = rootState;
                    previousState = rootState;
                    playClock.restart();
                } else if (currentState == GameState::HELP) {
                    currentState = rootState;
                    previousState = rootState;
                } else if (currentState == GameState::INPUT_SAVE ||
                           currentState == GameState::INPUT_LOAD) {
                    currentState = previousState;
                    if (currentState == GameState::SETTINGS) previousState = rootState;
                    messageBuffer = "";
                } else if (currentState == GameState::CONFIRM_HOME) {
                    currentState = GameState::PLAYING;
                    playClock.restart();
                } else if (currentState == GameState::INPUT_NAME ||
                           currentState == GameState::CONFIRM_OVERWRITE) {
                    currentState = returnToState;
                    currentInputName = "";
                }
            } else if (currentState == GameState::PLAYING) {
                if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::Up) {
                    if (kbCursorRow > 0) kbCursorRow--;
                } else if (event.key.code == sf::Keyboard::S || event.key.code == sf::Keyboard::Down) {
                    if (kbCursorRow < BOARD_SIZE - 1) kbCursorRow++;
                } else if (event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::Left) {
                    if (kbCursorCol > 0) kbCursorCol--;
                } else if (event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right) {
                    if (kbCursorCol < BOARD_SIZE - 1) kbCursorCol++;
                } else if (event.key.code == sf::Keyboard::Space ||
                           event.key.code == sf::Keyboard::Enter) {
                    if (isPlayerTurn) {
                        if (board.placePiece(kbCursorRow, kbCursorCol, -1)) {
                            hintTimer = 0.0f;
                            turnTimerSeconds = 30.0f;
                            moveHistory.push_back({kbCursorRow, kbCursorCol});
                            sound.setBuffer(clickBuffer);
                            sound.play();
                            winner = board.checkWinCondition(kbCursorRow, kbCursorCol, winR1, winC1, winR2, winC2);
                            isPlayerTurn = !isPlayerTurn;

                            if (!isPlayerTurn && !isPvP && winner == 2) {
                                botThinkingTimer = 0.0f;
                                botThinkingTarget = 0.5f + (std::rand() % 100) / 100.0f;
                            }

                            if (winner != 2) {
                                if (!isPvP && winner == 1) sound.setBuffer(loseBuffer);
                                else sound.setBuffer(winBuffer);
                                sound.play();
                                if (winner == -1) match.addScoreX();
                                else if (winner == 1) match.addScoreO();
                                currentState = GameState::GAME_OVER;
                            } else if (board.isFull()) {
                                winner = 0;
                                currentState = GameState::GAME_OVER;
                            }
                        }
                    }
                }
            }
        }
    }
}

void Game::update() {
    float dt = deltaClock.restart().asSeconds();

    if (messageTimer > 0.0f) {
        messageTimer -= dt;
        if (messageTimer <= 0.0f) messageBuffer = "";
    }

    if (currentState == GameState::PLAYING && hintTimer > 0.0f) {
        hintTimer -= dt;
    }

    if (currentState == GameState::LOADING) {
        bgFadeAlpha += dt * 170.0f;
        if (bgFadeAlpha > 255.0f) bgFadeAlpha = 255.0f;

        if (loadingClock.getElapsedTime().asSeconds() > 1.5f) {
            currentState = GameState::MENU;
        }
    } else if (currentState == GameState::MENU || currentState == GameState::MODE_SELECT) {
        if (btnFadeAlpha < 255.0f) {
            btnFadeAlpha += dt * 300.0f;
            if (btnFadeAlpha > 255.0f) btnFadeAlpha = 255.0f;
        }
    } else if (currentState == GameState::RPS && rpsPlayerChoice != 0 && !needsToPickTurn) {
        if (rpsClock.getElapsedTime().asSeconds() > 1.5f) {
            resetMatch();
            currentState = GameState::PLAYING;
        }
    } else if (currentState == GameState::PLAYING && winner == 2) {
        playTimeSeconds += playClock.restart().asSeconds();

        turnTimerSeconds -= dt;
        if (turnTimerSeconds <= 0.0f) {
            isPlayerTurn = !isPlayerTurn;
            turnTimerSeconds = 30.0f;
            if (!isPvP && !isPlayerTurn) {
                botThinkingTimer = 0.0f;
                botThinkingTarget = 0.5f + (std::rand() % 100) / 100.0f;
            }
        }

        displayTurnTimer += (turnTimerSeconds - displayTurnTimer) * 10.0f * dt;
        if (displayTurnTimer > 30.0f) displayTurnTimer = 30.0f;
        if (displayTurnTimer < 0.0f) displayTurnTimer = 0.0f;

        if (!isPvP && !isPlayerTurn) {
            botThinkingTimer += dt;
            if (botThinkingTimer >= botThinkingTarget) {
                std::pair<int, int> move = AI::getComputerMove(board, aiDifficulty);
                if (move.first != -1) {
                    board.placePiece(move.first, move.second, 1);
                    moveHistory.push_back({move.first, move.second});
                    sound.setBuffer(clickBuffer);
                    sound.play();
                    winner = board.checkWinCondition(move.first, move.second, winR1, winC1, winR2, winC2);
                }

                isPlayerTurn = true;
                turnTimerSeconds = 30.0f;

                if (winner != 2) {
                    if (!isPvP && winner == 1) sound.setBuffer(loseBuffer);
                    else sound.setBuffer(winBuffer);
                    sound.play();
                    if (winner == -1) match.addScoreX();
                    else if (winner == 1) match.addScoreO();
                    currentState = GameState::GAME_OVER;
                } else if (board.isFull()) {
                    winner = 0;
                    currentState = GameState::GAME_OVER;
                }
            }
        }
    } else if (currentState == GameState::GAME_OVER) {
        winAnimTimer += dt;
    } else {
        playClock.restart();
    }
}
