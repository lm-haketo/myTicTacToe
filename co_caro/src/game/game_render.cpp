#include "game/game.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
sf::ConvexShape createRoundedRect(float width, float height, float radius) {
    sf::ConvexShape shape;
    int pointsPerCorner = 15;
    shape.setPointCount(pointsPerCorner * 4);
    float pi = 3.141592654f;

    for (int i = 0; i < pointsPerCorner; ++i) {
        float angle = pi + (pi / 2.0f) * static_cast<float>(i) / (pointsPerCorner - 1);
        shape.setPoint(i, sf::Vector2f(radius + radius * std::cos(angle), radius + radius * std::sin(angle)));
    }
    for (int i = 0; i < pointsPerCorner; ++i) {
        float angle = 1.5f * pi + (pi / 2.0f) * static_cast<float>(i) / (pointsPerCorner - 1);
        shape.setPoint(i + pointsPerCorner, sf::Vector2f(width - radius + radius * std::cos(angle), radius + radius * std::sin(angle)));
    }
    for (int i = 0; i < pointsPerCorner; ++i) {
        float angle = 0.0f + (pi / 2.0f) * static_cast<float>(i) / (pointsPerCorner - 1);
        shape.setPoint(i + pointsPerCorner * 2, sf::Vector2f(width - radius + radius * std::cos(angle), height - radius + radius * std::sin(angle)));
    }
    for (int i = 0; i < pointsPerCorner; ++i) {
        float angle = 0.5f * pi + (pi / 2.0f) * static_cast<float>(i) / (pointsPerCorner - 1);
        shape.setPoint(i + pointsPerCorner * 3, sf::Vector2f(radius + radius * std::cos(angle), height - radius + radius * std::sin(angle)));
    }

    shape.setOrigin(width / 2.0f, height / 2.0f);
    return shape;
}
}  // namespace

void Game::render() {
    window.clear(colorBg);

    sf::Color p1Color(230, 57, 70);
    sf::Color p2Color(42, 157, 143);

    if (currentState == GameState::LOADING) drawLoading();
    else if (currentState == GameState::MENU) drawMenu();
    else if (currentState == GameState::MODE_SELECT) drawModeSelect();
    else if (currentState == GameState::HELP) {
        if (previousState == GameState::MENU) {
            drawMenu();
            sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(overlay);
        }

        sf::ConvexShape helpPanel = createRoundedRect(1000.0f, 660.0f, 25.0f);
        helpPanel.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
        helpPanel.setFillColor(settingsBox.getFillColor());
        helpPanel.setOutlineThickness(3.0f);
        helpPanel.setOutlineColor(settingsBox.getOutlineColor());
        window.draw(helpPanel);

        helpScreen.draw(window, colorText);
        btnIconBack.draw(window);
    } else if (currentState == GameState::SETTINGS) {
        drawSettings();
    } else if (currentState == GameState::RPS) {
        drawBoard();
        drawRPS();
    } else if (currentState == GameState::CONFIRM_HOME) {
        drawBoard();

        drawOverlay("Do you want to save before quitting?", "");

        sf::Color textColor = isDarkTheme ? sf::Color(220, 220, 220) : sf::Color(60, 60, 60);
        sf::Text statText = overlayText;
        statText.setCharacterSize(26);
        statText.setOutlineThickness(0.0f);
        statText.setFillColor(textColor);

        float leftX = 1280.0f / 2.0f - 160.0f;
        float rightX = 1280.0f / 2.0f + 160.0f;
        float statY = 720.0f / 2.0f - 20.0f;

        int m = static_cast<int>(playTimeSeconds) / 60;
        int s = static_cast<int>(playTimeSeconds) % 60;
        char totalTimeBuf[64];
        std::snprintf(totalTimeBuf, sizeof(totalTimeBuf), "Total Time: %02d:%02d", m, s);

        statText.setString(totalTimeBuf);
        sf::FloatRect tb = statText.getLocalBounds();
        statText.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
        statText.setPosition(leftX, statY - 25.0f);
        window.draw(statText);

        float turnProgress = displayTurnTimer / 30.0f;
        if (turnProgress < 0.0f) turnProgress = 0.0f;
        if (turnProgress > 1.0f) turnProgress = 1.0f;

        sf::RectangleShape turnBarBg(sf::Vector2f(200.0f, 12.0f));
        turnBarBg.setFillColor(isDarkTheme ? sf::Color(45, 54, 74) : sf::Color(200, 210, 220));
        turnBarBg.setOrigin(100.0f, 6.0f);
        turnBarBg.setPosition(leftX, statY + 25.0f);

        sf::RectangleShape turnBarFill(sf::Vector2f(200.0f * turnProgress, 12.0f));
        if (displayTurnTimer <= 5.0f) turnBarFill.setFillColor(sf::Color(230, 57, 70));
        else turnBarFill.setFillColor(sf::Color(42, 157, 143));
        turnBarFill.setOrigin(0.0f, 6.0f);
        turnBarFill.setPosition(leftX - 100.0f, statY + 25.0f);

        window.draw(turnBarBg);
        window.draw(turnBarFill);

        statText.setString("Total Moves\n\n" + std::to_string(moveHistory.size()));
        statText.setStyle(sf::Text::Bold);

        sf::FloatRect mb = statText.getLocalBounds();
        statText.setOrigin(mb.left + mb.width / 2.0f, mb.top + mb.height / 2.0f);
        statText.setPosition(rightX, statY);
        window.draw(statText);

        sf::RectangleShape divider(sf::Vector2f(2.0f, 80.0f));
        divider.setFillColor(isDarkTheme ? sf::Color(255, 255, 255, 30) : sf::Color(0, 0, 0, 30));
        divider.setOrigin(1.0f, 40.0f);
        divider.setPosition(1280.0f / 2.0f, statY);
        window.draw(divider);

        btnConfirmSaveYes.draw(window);
        btnConfirmSaveNo.draw(window);
        btnConfirmCancel.draw(window);
    } else if (currentState == GameState::INPUT_SAVE || currentState == GameState::INPUT_LOAD) {
        if (previousState == GameState::MENU) drawMenu();
        else if (previousState == GameState::MODE_SELECT) drawModeSelect();
        else if (previousState == GameState::SETTINGS) drawSettings();
        else drawBoard();

        sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);

        sf::ConvexShape dialog = createRoundedRect(640.0f, 540.0f, 25.0f);
        dialog.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
        dialog.setFillColor(settingsBox.getFillColor());
        dialog.setOutlineThickness(3.0f);
        dialog.setOutlineColor(settingsBox.getOutlineColor());
        window.draw(dialog);

        overlayText.setString(currentState == GameState::INPUT_SAVE ? "Save Game List:" : "Load Game List:");
        sf::FloatRect bounds = overlayText.getLocalBounds();
        overlayText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
        overlayText.setPosition(1280.0f / 2.0f, 130.0f);
        window.draw(overlayText);

        if (currentState == GameState::INPUT_SAVE) {
            btnAddNew.draw(window);
        }

        for (const auto& btn : btnSaveList) {
            btn.draw(window);
        }
        btnIconBack.draw(window);
    } else if (currentState == GameState::INPUT_NAME) {
        drawBoard();
        sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);

        sf::ConvexShape dialog = createRoundedRect(700.0f, 320.0f, 25.0f);
        dialog.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
        dialog.setFillColor(settingsBox.getFillColor());
        dialog.setOutlineThickness(3.0f);
        dialog.setOutlineColor(settingsBox.getOutlineColor());
        window.draw(dialog);

        overlayText.setString("Enter file name to save (Press Enter):");
        overlayText.setCharacterSize(32);
        sf::FloatRect bounds = overlayText.getLocalBounds();
        overlayText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
        overlayText.setPosition(1280.0f / 2.0f, 720.0f / 2.0f - 90.0f);
        window.draw(overlayText);

        sf::RectangleShape inputField(sf::Vector2f(520.0f, 65.0f));
        inputField.setOrigin(260.0f, 32.5f);
        inputField.setPosition(1280.0f / 2.0f, 720.0f / 2.0f + 25.0f);
        inputField.setFillColor(sf::Color::White);
        inputField.setOutlineThickness(2.0f);
        inputField.setOutlineColor(sf::Color(168, 179, 195));
        window.draw(inputField);

        fileInputText.setString(currentInputName);
        fileInputText.setCharacterSize(40);
        sf::FloatRect textBounds = fileInputText.getLocalBounds();
        fileInputText.setOrigin(0.0f, textBounds.top + textBounds.height / 2.0f);

        fileInputText.setPosition(1280.0f / 2.0f - 240.0f, 720.0f / 2.0f + 25.0f);
        window.draw(fileInputText);
    } else if (currentState == GameState::CONFIRM_OVERWRITE) {
        drawBoard();
        sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        window.draw(overlay);

        sf::ConvexShape dialog = createRoundedRect(600.0f, 280.0f, 25.0f);
        dialog.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
        dialog.setFillColor(settingsBox.getFillColor());
        dialog.setOutlineThickness(3.0f);
        dialog.setOutlineColor(settingsBox.getOutlineColor());
        window.draw(dialog);

        overlayText.setString("File already exists.\nDo you want to overwrite it?");
        sf::FloatRect bounds = overlayText.getLocalBounds();
        overlayText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
        overlayText.setPosition(1280.0f / 2.0f, 720.0f / 2.0f - 60.0f);
        window.draw(overlayText);

        btnConfirmOverwriteYes.draw(window);
        btnConfirmOverwriteNo.draw(window);
    } else if (currentState == GameState::PLAYING || currentState == GameState::GAME_OVER) {
        float leftCX = 160.0f;
        float rightCX = 1280.0f - 160.0f;

        drawBoard();

        auto drawRoundedBox = [&](float x, float y, float w, float h) {
            sf::ConvexShape box = createRoundedRect(w, h, 15.0f);
            box.setPosition(x, y);
            box.setFillColor(isDarkTheme ? sf::Color(0, 0, 0, 150) : sf::Color(255, 255, 255, 220));
            box.setOutlineThickness(2.0f);
            box.setOutlineColor(isDarkTheme ? sf::Color(255, 255, 255, 50) : sf::Color(0, 0, 0, 40));
            window.draw(box);
        };

        sf::Color defaultFill = isDarkTheme ? sf::Color(240, 240, 240) : sf::Color(40, 40, 40);
        sf::Color outlineCol = isDarkTheme ? sf::Color(20, 20, 20) : sf::Color(240, 240, 240);

        auto applyOutline = [&](sf::Text& txt, bool forceDefaultColor = false) {
            if (forceDefaultColor) {
                txt.setFillColor(defaultFill);
            }
            txt.setOutlineColor(outlineCol);
            txt.setOutlineThickness(2.5f);
        };

        drawRoundedBox(leftCX, 140.0f, 240.0f, 50.0f);

        std::string formatStr = "1 Round";
        if (match.getFormat() == MatchFormat::BO3) formatStr = "3 Rounds";
        else if (match.getFormat() == MatchFormat::BO5) formatStr = "5 Rounds";
        textMatchFormat.setString("Format: " + formatStr);
        applyOutline(textMatchFormat, true);

        sf::FloatRect fB = textMatchFormat.getLocalBounds();
        textMatchFormat.setOrigin(fB.left + fB.width / 2.0f, fB.top + fB.height / 2.0f);
        textMatchFormat.setPosition(leftCX, 137.0f);
        window.draw(textMatchFormat);

        drawRoundedBox(leftCX, 240.0f, 240.0f, 110.0f);
        textScoreX.setString(isPvP ? ("P1 (X) : " + std::to_string(match.getScoreX()))
                                   : ("You (X) : " + std::to_string(match.getScoreX())));
        textScoreX.setFillColor(p1Color);
        applyOutline(textScoreX, false);
        sf::FloatRect sXB = textScoreX.getLocalBounds();
        textScoreX.setOrigin(sXB.left + sXB.width / 2.0f, sXB.top + sXB.height / 2.0f);
        textScoreX.setPosition(leftCX, 215.0f);

        textScoreO.setString(isPvP ? ("P2 (O) : " + std::to_string(match.getScoreO()))
                                   : ("Bot (O) : " + std::to_string(match.getScoreO())));
        textScoreO.setFillColor(p2Color);
        applyOutline(textScoreO, false);
        sf::FloatRect sOB = textScoreO.getLocalBounds();
        textScoreO.setOrigin(sOB.left + sOB.width / 2.0f, sOB.top + sOB.height / 2.0f);
        textScoreO.setPosition(leftCX, 265.0f);

        window.draw(textScoreX);
        window.draw(textScoreO);

        int m = static_cast<int>(playTimeSeconds) / 60;
        int s = static_cast<int>(playTimeSeconds) % 60;
        char timeBuf[10];
        std::snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", m, s);
        textTimer.setString(timeBuf);
        applyOutline(textTimer, true);
        sf::FloatRect tb = textTimer.getLocalBounds();
        textTimer.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
        textTimer.setPosition(leftCX, 360.0f);
        window.draw(textTimer);

        if (currentState == GameState::PLAYING) {
            float turnProgress = displayTurnTimer / 30.0f;
            if (turnProgress < 0.0f) turnProgress = 0.0f;
            if (turnProgress > 1.0f) turnProgress = 1.0f;

            sf::RectangleShape turnBarBg(sf::Vector2f(220.0f, 10.0f));
            turnBarBg.setFillColor(isDarkTheme ? sf::Color(45, 54, 74) : sf::Color(200, 210, 220));
            turnBarBg.setOrigin(110.0f, 5.0f);
            turnBarBg.setPosition(leftCX, 420.0f);

            sf::RectangleShape turnBarFill(sf::Vector2f(220.0f * turnProgress, 10.0f));
            if (displayTurnTimer <= 5.0f) turnBarFill.setFillColor(p1Color);
            else turnBarFill.setFillColor(sf::Color(42, 157, 143));
            turnBarFill.setOrigin(0.0f, 5.0f);
            turnBarFill.setPosition(leftCX - 110.0f, 420.0f);

            window.draw(turnBarBg);
            window.draw(turnBarFill);
        }

        drawRoundedBox(leftCX, 510.0f, 240.0f, 110.0f);
        int cX = board.countPieces(-1);
        textXCount.setString("X Pieces: " + std::to_string(cX));
        applyOutline(textXCount, true);
        sf::FloatRect xB = textXCount.getLocalBounds();
        textXCount.setOrigin(xB.left + xB.width / 2.0f, xB.top + xB.height / 2.0f);
        textXCount.setPosition(leftCX, 485.0f);

        int cO = board.countPieces(1);
        textOCount.setString("O Pieces: " + std::to_string(cO));
        applyOutline(textOCount, true);
        sf::FloatRect oB = textOCount.getLocalBounds();
        textOCount.setOrigin(oB.left + oB.width / 2.0f, oB.top + oB.height / 2.0f);
        textOCount.setPosition(leftCX, 535.0f);

        window.draw(textXCount);
        window.draw(textOCount);

        if (currentState == GameState::PLAYING) {
            drawRoundedBox(rightCX, 260.0f, 240.0f, 110.0f);
            statusText.setCharacterSize(24);
            statusText.setStyle(sf::Text::Regular);

            if (isPvP) {
                statusText.setString(isPlayerTurn ? "Turn:\nP1 (WASD)" : "Turn:\nP2 (Mouse)");
                statusText.setFillColor(isPlayerTurn ? p1Color : p2Color);
            } else {
                if (isPlayerTurn) {
                    statusText.setString("Turn:\nYou (X)");
                    statusText.setFillColor(p1Color);
                } else {
                    statusText.setFillColor(p2Color);
                    int dots = static_cast<int>(botThinkingTimer * 2.0f) % 4;
                    std::string dotStr = "";
                    for (int d = 0; d < dots; d++) dotStr += ".";
                    statusText.setString("Thinking" + dotStr);
                }
            }
            applyOutline(statusText, false);
            sf::FloatRect sb = statusText.getLocalBounds();
            statusText.setOrigin(sb.left + sb.width / 2.0f, sb.top + sb.height / 2.0f);
            statusText.setPosition(rightCX, 260.0f);
            window.draw(statusText);

            drawRoundedBox(rightCX, 460.0f, 240.0f, 110.0f);
            textUndoX.setString("P1 Undo: " + std::to_string(undoCountX));
            applyOutline(textUndoX, true);
            sf::FloatRect uxB = textUndoX.getLocalBounds();
            textUndoX.setOrigin(uxB.left + uxB.width / 2.0f, uxB.top + uxB.height / 2.0f);
            textUndoX.setPosition(rightCX, 435.0f);

            textUndoO.setString((isPvP ? "P2 Undo: " : "Bot Undo: ") + std::to_string(undoCountO));
            applyOutline(textUndoO, true);
            sf::FloatRect uoB = textUndoO.getLocalBounds();
            textUndoO.setOrigin(uoB.left + uoB.width / 2.0f, uoB.top + uoB.height / 2.0f);
            textUndoO.setPosition(rightCX, 485.0f);

            window.draw(textUndoX);
            window.draw(textUndoO);
        } else {
            bool isWin = false;
            if (isPvP) {
                isWin = (winner == -1 || winner == 1);
            } else {
                isWin = (winner == -1);
            }

            bool isDraw = (winner == 0);

            float rCX = 1120.0f;
            float boxCenterY = 270.0f;
            float pulse = 1.0f + 0.05f * std::sin(winAnimTimer * 5.0f);

            auto drawScatter = [&](sf::Sprite& spr, float x, float y, float scl) {
                spr.setPosition(x, y);
                spr.setScale(scl, scl);
                window.draw(spr);
            };

            if (isWin && !isDraw) {
                drawScatter(sprVicConfetti, 250.0f, 150.0f, 1.5f);
                drawScatter(sprVicConfetti, 1050.0f, 600.0f, 1.5f);
                drawScatter(sprVicPhao, 400.0f, 500.0f, pulse * 1.0f);
                drawScatter(sprVicFireworkGreen, 800.0f, 120.0f, pulse * 0.8f);
                drawScatter(sprVicFireworkRed, 350.0f, 200.0f, pulse * 0.7f);
                drawScatter(sprVicFireworkBlue, 900.0f, 500.0f, pulse * 0.9f);
                drawScatter(sprVicStar, 150.0f, 400.0f, pulse * 0.5f);
                drawScatter(sprVicStar, 1150.0f, 250.0f, pulse * 0.6f);

                sprVicShine.setPosition(rCX, boxCenterY);
                sprVicShine.setScale(pulse * 0.5f, pulse * 0.5f);
                window.draw(sprVicShine);

                sprVicLeaf.setPosition(rCX, boxCenterY);
                sprVicLeaf.setScale(pulse * 0.5f, pulse * 0.5f);
                window.draw(sprVicLeaf);

                sprVicCup.setPosition(rCX, boxCenterY);
                sprVicCup.setScale(pulse * 0.5f, pulse * 0.5f);
                window.draw(sprVicCup);

                sprVicTitle.setPosition(rCX, boxCenterY - 130.0f);
                sprVicTitle.setScale(pulse * 0.6f, pulse * 0.6f);
                window.draw(sprVicTitle);
            } else {
                drawScatter(sprGoDust, 250.0f, 150.0f, 1.5f);
                drawScatter(sprGoDust, 1050.0f, 600.0f, 1.5f);
                drawScatter(sprGoFirework, 350.0f, 200.0f, pulse * 0.3f);
                drawScatter(sprGoFirework, 900.0f, 500.0f, pulse * 0.4f);
                drawScatter(sprGoCoin, 800.0f, 120.0f, pulse * 0.8f);
                drawScatter(sprGoHead, 1150.0f, 250.0f, pulse * 0.6f);

                sprGoLeaf.setPosition(rCX, boxCenterY);
                sprGoLeaf.setScale(pulse * 0.5f, pulse * 0.5f);
                window.draw(sprGoLeaf);

                sprGoBroken.setPosition(rCX, boxCenterY);
                sprGoBroken.setScale(pulse * 0.5f, pulse * 0.5f);
                window.draw(sprGoBroken);

                sprGoSkull.setTexture(texGoSkull);
                sprGoSkull.setPosition(rCX, boxCenterY);
                sprGoSkull.setScale(pulse * 0.4f, pulse * 0.4f);
                window.draw(sprGoSkull);

                sprGoTitle.setPosition(rCX, boxCenterY - 130.0f);
                sprGoTitle.setScale(pulse * 0.6f, pulse * 0.6f);
                window.draw(sprGoTitle);

                int starFrame = static_cast<int>(winAnimTimer * 4.0f) % 3;
                if (starFrame == 0) sprGoSadStar.setTexture(texGoStar);
                else if (starFrame == 1) sprGoSadStar.setTexture(texGoSad);
                else sprGoSadStar.setTexture(texGoOrange);

                drawScatter(sprGoSadStar, 150.0f, 150.0f, pulse * 0.7f);
                drawScatter(sprGoSadStar, 1100.0f, 400.0f, pulse * 0.6f);
            }

            std::string textStatus = "";
            if (winner == -1) textStatus = isPvP ? "P1 (X) WINS!" : "YOU WIN!";
            else if (winner == 1) textStatus = isPvP ? "P2 (O) WINS!" : "BOT WINS!";
            else textStatus = "DRAW!";

            sf::Text tStatus = statusText;
            tStatus.setString(textStatus);
            tStatus.setCharacterSize(22);
            tStatus.setStyle(sf::Text::Bold);
            applyOutline(tStatus, true);
            sf::FloatRect bS = tStatus.getLocalBounds();
            tStatus.setOrigin(bS.left + bS.width / 2.0f, bS.top + bS.height / 2.0f);
            tStatus.setPosition(rCX, boxCenterY + 95.0f);
            window.draw(tStatus);

            if (match.getFormat() != MatchFormat::BO1 && match.getSeriesWinner() == 2) {
                btnSpriteGoAgain.label.setString("PLAY NEXT GAME");
            } else {
                btnSpriteGoAgain.label.setString("PLAY AGAIN");
            }

            auto alignLeftButtonUI = [&](ImageButton& btn) {
                sf::FloatRect bgBounds = btn.sprite.getGlobalBounds();
                float y = btn.sprite.getPosition().y;

                float logoX = bgBounds.left + 45.0f;
                btn.logo.setPosition(logoX, y);

                sf::FloatRect textBounds = btn.label.getLocalBounds();
                btn.label.setOrigin(0.0f, textBounds.top + textBounds.height / 2.0f);
                btn.label.setPosition(logoX + 40.0f, y - 1.0f);
            };

            alignLeftButtonUI(btnSpriteGoSave);
            alignLeftButtonUI(btnSpriteGoAgain);
            alignLeftButtonUI(btnSpriteGoHome);

            btnSpriteGoSave.draw(window);
            btnSpriteGoAgain.draw(window);
            btnSpriteGoHome.draw(window);
        }

        btnIconSettings.draw(window);
        btnIconHelp.draw(window);
        btnIconHome.draw(window);
        btnIconMusic.draw(window);
        if (currentState == GameState::PLAYING) {
            btnIconUndo.draw(window);
            btnIconHint.draw(window);
        }
    }

    window.display();
}

void Game::drawOverlay(const std::string& mainText, const std::string& subText) {
    sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(overlay);

    sf::ConvexShape dialog = createRoundedRect(750.0f, 420.0f, 25.0f);
    dialog.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
    dialog.setFillColor(settingsBox.getFillColor());
    dialog.setOutlineThickness(3.0f);
    dialog.setOutlineColor(settingsBox.getOutlineColor());
    window.draw(dialog);

    overlayText.setString(mainText);
    sf::Color dialogDefault = isDarkTheme ? sf::Color(40, 40, 40) : sf::Color(240, 240, 240);
    sf::Color dialogOutline = isDarkTheme ? sf::Color(240, 240, 240) : sf::Color(20, 20, 20);
    overlayText.setFillColor(dialogDefault);
    overlayText.setOutlineColor(dialogOutline);
    overlayText.setOutlineThickness(2.5f);
    sf::FloatRect bounds = overlayText.getLocalBounds();
    overlayText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    overlayText.setPosition(1280.0f / 2.0f, 720.0f / 2.0f - 160.0f);
    window.draw(overlayText);

    if (!subText.empty()) {
        sf::Text subOverlay = overlayText;
        subOverlay.setString(subText);
        subOverlay.setCharacterSize(26);
        sf::FloatRect subBounds = subOverlay.getLocalBounds();
        subOverlay.setOrigin(subBounds.left + subBounds.width / 2.0f, subBounds.top + subBounds.height / 2.0f);
        subOverlay.setPosition(1280.0f / 2.0f, 720.0f / 2.0f);
        window.draw(subOverlay);
    }
}

void Game::drawSettings() {
    sf::Sprite bg = isDarkTheme ? sprBgMenuDark : sprBgMenuLight;
    if (bg.getTexture() != nullptr) window.draw(bg);

    sf::RectangleShape overlay(sf::Vector2f(1280.0f, 720.0f));
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(overlay);

    sf::ConvexShape setPanel = createRoundedRect(700.0f, 450.0f, 25.0f);
    setPanel.setPosition(1280.0f / 2.0f, 720.0f / 2.0f + 50.0f);
    setPanel.setFillColor(settingsBox.getFillColor());
    setPanel.setOutlineThickness(3.0f);
    setPanel.setOutlineColor(settingsBox.getOutlineColor());
    window.draw(setPanel);

    sf::Text sTitle = titleText;
    sTitle.setString("Settings");
    sf::Color sTitleFill = isDarkTheme ? sf::Color::Black : sf::Color::White;
    sf::Color sTitleOut = isDarkTheme ? sf::Color::White : sf::Color::Black;
    sTitle.setFillColor(sTitleFill);
    sTitle.setOutlineColor(sTitleOut);
    sTitle.setOutlineThickness(2.5f);
    sf::FloatRect b = sTitle.getLocalBounds();
    sTitle.setOrigin(b.left + b.width / 2.0f, b.top + b.height / 2.0f);
    sTitle.setPosition(1280.0f / 2.0f, 130.0f);
    window.draw(sTitle);

    window.draw(labelFormat);
    window.draw(labelTheme);
    window.draw(labelDiff);
    window.draw(labelMusic);

    btnSetFormat.draw(window);
    themeToggle.draw(window);
    btnSetDiff.draw(window);
    musicToggle.draw(window);

    if (rootState == GameState::PLAYING) {
        btnSpriteSetLoad.draw(window);
        btnSpriteSetExit.draw(window);
    }
    btnIconBack.draw(window);
}

void Game::drawModeSelect() {
    sf::Sprite bg = isDarkTheme ? sprBgModeDark : sprBgModeLight;
    if (bg.getTexture() != nullptr) {
        window.draw(bg);
    } else {
        bg = isDarkTheme ? sprBgMenuDark : sprBgMenuLight;
        if (bg.getTexture() != nullptr) window.draw(bg);
    }

    sf::Text sTitle = titleText;
    sTitle.setString("Select Game Mode");
    sf::Color sTitleFill = isDarkTheme ? sf::Color::Black : sf::Color::White;
    sf::Color sTitleOut = isDarkTheme ? sf::Color::White : sf::Color::Black;
    sTitle.setFillColor(sTitleFill);
    sTitle.setOutlineColor(sTitleOut);
    sTitle.setOutlineThickness(2.5f);
    sf::FloatRect b = sTitle.getLocalBounds();
    sTitle.setOrigin(b.left + b.width / 2.0f, b.top + b.height / 2.0f);
    sTitle.setPosition(1280.0f / 2.0f, 150.0f);
    window.draw(sTitle);

    btnSpritePvE.draw(window);
    btnSpritePvP.draw(window);
    btnSpriteLoad.draw(window);
    btnIconBack.draw(window);

    if (btnFadeAlpha < 255.0f && bg.getTexture() != nullptr) {
        bg.setColor(sf::Color(255, 255, 255, 255 - static_cast<sf::Uint8>(btnFadeAlpha)));
        window.draw(bg);
        bg.setColor(sf::Color(255, 255, 255, 255));
    }
}

void Game::drawLoading() {
    sf::Sprite bg = isDarkTheme ? sprBgMenuDark : sprBgMenuLight;
    if (bg.getTexture() != nullptr) {
        bg.setColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(bgFadeAlpha)));
        window.draw(bg);
    }

    loadingText.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(bgFadeAlpha)));
    loadingText.setOutlineColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(bgFadeAlpha)));
    window.draw(loadingText);

    float progress = loadingClock.getElapsedTime().asSeconds() / 1.5f;
    if (progress > 1.0f) progress = 1.0f;

    sf::RectangleShape barBg(sf::Vector2f(500.0f, 20.0f));
    barBg.setFillColor(sf::Color(100, 100, 100, static_cast<sf::Uint8>(bgFadeAlpha)));
    barBg.setOrigin(250.0f, 10.0f);
    barBg.setPosition(1280.0f / 2.0f, 720.0f / 2.0f + 20.0f);

    sf::RectangleShape barFill(sf::Vector2f(500.0f * progress, 20.0f));
    barFill.setFillColor(sf::Color(42, 157, 143, static_cast<sf::Uint8>(bgFadeAlpha)));
    barFill.setPosition(1280.0f / 2.0f - 250.0f, 720.0f / 2.0f + 10.0f);

    window.draw(barBg);
    window.draw(barFill);
}

void Game::drawMenu() {
    sf::Sprite bg = isDarkTheme ? sprBgMenuDark : sprBgMenuLight;
    if (bg.getTexture() != nullptr) window.draw(bg);

    titleText.setString("Game Co Caro");
    sf::Color titleFill = isDarkTheme ? sf::Color::Black : sf::Color::White;
    sf::Color titleOut = isDarkTheme ? (sprBgMenuDark.getTexture() != nullptr ? sf::Color::White : sf::Color::Black) : sf::Color::Black;
    titleText.setFillColor(titleFill);
    titleText.setOutlineColor(titleOut);
    titleText.setOutlineThickness(2.5f);
    sf::FloatRect bounds = titleText.getLocalBounds();
    titleText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    window.draw(titleText);

    btnSpritePlay.draw(window);
    btnSpriteSettings.draw(window);
    btnSpriteHelp.draw(window);
    btnSpriteExit.draw(window);

    if (btnFadeAlpha < 255.0f && bg.getTexture() != nullptr) {
        bg.setColor(sf::Color(255, 255, 255, 255 - static_cast<sf::Uint8>(btnFadeAlpha)));
        window.draw(bg);
        bg.setColor(sf::Color(255, 255, 255, 255));
    }
}

void Game::drawRPS() {
    std::string text = (rpsPlayerChoice == 0) ? "Rock Paper Scissors to decide turn" : rpsMessage;
    drawOverlay(text, "");

    if (rpsPlayerChoice == 0) {
        btnRPSRock.draw(window);
        btnRPSScissors.draw(window);
        btnRPSPaper.draw(window);
    } else {
        sprRPSPlayerChoice.setPosition(1280.0f / 2.0f - 200.0f, 720.0f / 2.0f - 40.0f);
        window.draw(sprRPSPlayerChoice);

        sf::Text vsText;
        vsText.setFont(font);
        vsText.setString("VS");
        vsText.setCharacterSize(60);
        vsText.setFillColor(sf::Color::Red);
        sf::FloatRect vB = vsText.getLocalBounds();
        vsText.setOrigin(vB.width / 2.0f, vB.height / 2.0f);
        vsText.setPosition(1280.0f / 2.0f, 720.0f / 2.0f - 40.0f);
        window.draw(vsText);

        sprRPSBotChoice.setPosition(1280.0f / 2.0f + 200.0f, 720.0f / 2.0f - 40.0f);
        window.draw(sprRPSBotChoice);

        if (needsToPickTurn) {
            btnPickX.draw(window);
            btnPickO.draw(window);
        } else {
            bool playerWonRPS = ((rpsPlayerChoice == 1 && rpsBotChoice == 2) ||
                                 (rpsPlayerChoice == 2 && rpsBotChoice == 3) ||
                                 (rpsPlayerChoice == 3 && rpsBotChoice == 1));
            if (playerWonRPS) {
                if (isPlayerTurn) btnPickX.draw(window);
                else btnPickO.draw(window);
            }
        }
    }
}

void Game::drawBoard() {
    sf::Color p1Color(230, 57, 70);
    sf::Color p2Color(42, 157, 143);

    if (isDarkTheme && sprBgGameDark.getTexture() != nullptr) {
        window.draw(sprBgGameDark);
    } else if (!isDarkTheme && sprBgGameLight.getTexture() != nullptr) {
        window.draw(sprBgGameLight);
    }

    float bOffsetX = (1280.0f - BOARD_SIZE * CELL_SIZE) / 2.0f;
    float bOffsetY = (720.0f - BOARD_SIZE * CELL_SIZE) / 2.0f;

    for (int i = 0; i <= BOARD_SIZE; i++) {
        sf::RectangleShape lineH(sf::Vector2f(static_cast<float>(BOARD_SIZE * CELL_SIZE), 2.0f));
        lineH.setPosition(bOffsetX, bOffsetY + static_cast<float>(i * CELL_SIZE));
        lineH.setFillColor(colorGrid);
        window.draw(lineH);

        sf::RectangleShape lineV(sf::Vector2f(2.0f, static_cast<float>(BOARD_SIZE * CELL_SIZE)));
        lineV.setPosition(bOffsetX + static_cast<float>(i * CELL_SIZE), bOffsetY);
        lineV.setFillColor(colorGrid);
        window.draw(lineV);
    }

    if (hintTimer > 0.0f) {
        sf::RectangleShape hBox(sf::Vector2f(static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)));
        hBox.setPosition(bOffsetX + static_cast<float>(hintCol * CELL_SIZE),
                         bOffsetY + static_cast<float>(hintRow * CELL_SIZE));
        hBox.setFillColor(sf::Color(233, 196, 106, 100));
        hBox.setOutlineThickness(3.0f);
        hBox.setOutlineColor(sf::Color(233, 196, 106));
        window.draw(hBox);
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.getCell(i, j) == -1) {
                sf::RectangleShape l1(sf::Vector2f(static_cast<float>(CELL_SIZE) - 15.0f, 6.0f));
                l1.setFillColor(p1Color);
                l1.setOrigin((static_cast<float>(CELL_SIZE) - 15.0f) / 2.0f, 3.0f);
                l1.setPosition(bOffsetX + static_cast<float>(j * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f,
                               bOffsetY + static_cast<float>(i * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f);
                l1.setRotation(45.0f);
                sf::RectangleShape l2 = l1;
                l2.setRotation(-45.0f);
                window.draw(l1);
                window.draw(l2);
            } else if (board.getCell(i, j) == 1) {
                sf::CircleShape c(static_cast<float>(CELL_SIZE) / 2.0f - 10.0f);
                c.setFillColor(sf::Color::Transparent);
                c.setOutlineThickness(6.0f);
                c.setOutlineColor(p2Color);
                c.setPosition(bOffsetX + static_cast<float>(j * CELL_SIZE) + 10.0f,
                              bOffsetY + static_cast<float>(i * CELL_SIZE) + 10.0f);
                window.draw(c);
            }
        }
    }

    if (!moveHistory.empty() && (currentState == GameState::PLAYING || currentState == GameState::GAME_OVER)) {
        std::pair<int, int> lastMove = moveHistory.back();
        sf::RectangleShape hl(sf::Vector2f(static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)));
        hl.setPosition(bOffsetX + lastMove.second * static_cast<float>(CELL_SIZE),
                       bOffsetY + lastMove.first * static_cast<float>(CELL_SIZE));
        hl.setFillColor(sf::Color(255, 255, 255, 30));
        hl.setOutlineThickness(3.0f);
        hl.setOutlineColor(sf::Color(233, 196, 106, 220));
        window.draw(hl);
    }

    if (currentState == GameState::PLAYING) {
        sf::RectangleShape cursor(sf::Vector2f(static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)));
        cursor.setPosition(bOffsetX + static_cast<float>(kbCursorCol * CELL_SIZE),
                           bOffsetY + static_cast<float>(kbCursorRow * CELL_SIZE));
        cursor.setFillColor(sf::Color(168, 179, 195, 50));
        cursor.setOutlineThickness(2.0f);
        cursor.setOutlineColor(sf::Color(168, 179, 195));
        window.draw(cursor);
    }

    if (winner != 2 && winner != 0 && winR1 != -1) {
        float x1 = bOffsetX + static_cast<float>(winC1 * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f;
        float y1 = bOffsetY + static_cast<float>(winR1 * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f;
        float x2 = bOffsetX + static_cast<float>(winC2 * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f;
        float y2 = bOffsetY + static_cast<float>(winR2 * CELL_SIZE) + static_cast<float>(CELL_SIZE) / 2.0f;

        float targetLength = std::sqrt(std::pow(x2 - x1, 2.0f) + std::pow(y2 - y1, 2.0f));
        float angle = std::atan2(y2 - y1, x2 - x1) * 180.0f / 3.14159f;

        float animDuration = 0.5f;
        float currentLength = targetLength;
        if (currentState == GameState::GAME_OVER) {
            currentLength = std::min(targetLength, targetLength * (winAnimTimer / animDuration));
        }

        sf::RectangleShape winLine(sf::Vector2f(currentLength + 10.0f, 8.0f));
        winLine.setFillColor(sf::Color(233, 196, 106, 230));
        winLine.setOrigin(5.0f, 4.0f);
        winLine.setPosition(x1, y1);
        winLine.setRotation(angle);
        window.draw(winLine);
    }
}
