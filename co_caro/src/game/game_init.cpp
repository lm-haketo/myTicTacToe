#include "game/game.h"
#include "utils/path_utils.h"

#include <fstream>
#include <iostream>

void Game::loadAssets() {
    if (!font.loadFromFile(PathUtils::resolveAsset("assets/fonts/Lexend-Medium.ttf"))) {}
    if (!pixelFont.loadFromFile(PathUtils::resolveAsset("assets/fonts/Pixeled.ttf"))) {}
    if (!clickBuffer.loadFromFile(PathUtils::resolveAsset("assets/audio/sfx/click.wav"))) {}
    if (!winBuffer.loadFromFile(PathUtils::resolveAsset("assets/audio/sfx/winsound.wav"))) {}
    if (!loseBuffer.loadFromFile(PathUtils::resolveAsset("assets/audio/sfx/losesound.wav"))) {}

    if (!texSwitchOn.loadFromFile(PathUtils::resolveAsset("assets/textures/switch/switch_on.png"))) {}
    if (!texSwitchOff.loadFromFile(PathUtils::resolveAsset("assets/textures/switch/switch_off.png"))) {}
    if (!texThemeDark.loadFromFile(PathUtils::resolveAsset("assets/textures/switch/switch_dark.png"))) {}
    if (!texThemeLight.loadFromFile(PathUtils::resolveAsset("assets/textures/switch/switch_light.png"))) {}

    if (!texRPSRockNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/rock_normal.png"))) {}
    if (!texRPSRockHover.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/rock_hover.png"))) {}
    if (!texRPSScissorsNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/scissors_normal.png"))) {}
    if (!texRPSScissorsHover.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/scissors_hover.png"))) {}
    if (!texRPSPaperNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/paper_normal.png"))) {}
    if (!texRPSPaperHover.loadFromFile(PathUtils::resolveAsset("assets/textures/r_p_s/paper_hover.png"))) {}

    if (!texBgMenuDark.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/dark_mode.png"))) {}
    if (!texBgMenuLight.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/light_mode.png"))) {}
    if (!texBgModeDark.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/choose_gameplay_dark_mode.png"))) {}
    if (!texBgModeLight.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/choose_gameplay_light_mode.png"))) {}
    if (!texBgGameLight.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/gameplay_light.png"))) {}
    if (!texBgGameDark.loadFromFile(PathUtils::resolveAsset("assets/backgrounds/gameplay_dark.png"))) {}

    if (!texLongEmptyNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/long_button_normal.png"))) {}
    if (!texLongEmptyHover.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/long_button_hover.png"))) {}
    if (!texSquareEmptyNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/button_normal.png"))) {}
    if (!texSquareEmptyHover.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/button_hover.png"))) {}
    if (!texExitNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/exit_normal.png"))) {}
    if (!texExitHover.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/exit_hover.png"))) {}

    if (!texLessLongEmptyNorm.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/less_long_button_normal.png"))) {}
    if (!texLessLongEmptyHover.loadFromFile(PathUtils::resolveAsset("assets/textures/buttons/less_long_button_hover.png"))) {}

    if (!texLogoPlay.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/play.png"))) {}
    if (!texLogoSingle.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/singleplayer.png"))) {}
    if (!texLogoMulti.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/multiplayer.png"))) {}
    if (!texLogoBack.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/back.png"))) {}
    if (!texLogoSetting.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/setting.png"))) {}
    if (!texLogoHelp.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/help.png"))) {}
    if (!texLogoHint.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/hint.png"))) {}
    if (!texLogoHome.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/home.png"))) {}
    if (!texLogoUndo.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/undo.png"))) {}
    if (!texLogoSave.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/save.png"))) {}
    if (!texLogoQuestion.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/question_mark.png"))) {}
    if (!texLogoMusicOn.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/music_on.png"))) {}
    if (!texLogoMusicOff.loadFromFile(PathUtils::resolveAsset("assets/textures/logo/music_off.png"))) {}

    if (!texVicTitle.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/victory.png"))) {}
    if (!texVicCup.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/cup.png"))) {}
    if (!texVicLeaf.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/la.png"))) {}
    if (!texVicFireworkRed.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/red.png"))) {}
    if (!texVicFireworkBlue.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/blue.png"))) {}
    if (!texVicFireworkGreen.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/green.png"))) {}
    if (!texVicConfetti.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/giay.png"))) {}
    if (!texVicStar.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/sao.png"))) {}
    if (!texVicShine.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/shine.png"))) {}
    if (!texVicPhao.loadFromFile(PathUtils::resolveAsset("assets/textures/victory/phao.png"))) {}

    if (!texGoTitle.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/image_30c3722f.png"))) {}
    if (!texGoSkull.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/skull.png"))) {}
    if (!texGoSkull2.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/skull2.png"))) {}
    if (!texGoShield.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/khien.png"))) {}
    if (!texGoBroken.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/broken.png"))) {}
    if (!texGoDust.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/dust.png"))) {}
    if (!texGoSad.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/sad.png"))) {}
    if (!texGoStar.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/star.png"))) {}
    if (!texGoOrange.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/orange.png"))) {}
    if (!texGoFirework.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/firework.png"))) {}
    if (!texGoCoin.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/coin.png"))) {}
    if (!texGoHead.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/head.png"))) {}
    if (!texGoLeaf.loadFromFile(PathUtils::resolveAsset("assets/textures/gameover/leaf.png"))) {}

    auto setupBg = [](sf::Sprite& spr, sf::Texture& tex) {
        if (tex.getSize().x == 0) return;
        spr.setTexture(tex);
        spr.setScale(WINDOW_WIDTH / static_cast<float>(tex.getSize().x),
                     WINDOW_HEIGHT / static_cast<float>(tex.getSize().y));
    };

    setupBg(sprBgMenuDark, texBgMenuDark);
    setupBg(sprBgMenuLight, texBgMenuLight);
    setupBg(sprBgModeDark, texBgModeDark);
    setupBg(sprBgModeLight, texBgModeLight);
    setupBg(sprBgGameLight, texBgGameLight);
    setupBg(sprBgGameDark, texBgGameDark);

    auto initDecorSpr = [](sf::Sprite& spr, sf::Texture& tex) {
        if (tex.getSize().x > 0) {
            spr.setTexture(tex);
            spr.setOrigin(tex.getSize().x / 2.0f, tex.getSize().y / 2.0f);
        }
    };

    initDecorSpr(sprVicTitle, texVicTitle);
    initDecorSpr(sprVicCup, texVicCup);
    initDecorSpr(sprVicLeaf, texVicLeaf);
    initDecorSpr(sprVicFireworkRed, texVicFireworkRed);
    initDecorSpr(sprVicFireworkBlue, texVicFireworkBlue);
    initDecorSpr(sprVicFireworkGreen, texVicFireworkGreen);
    initDecorSpr(sprVicConfetti, texVicConfetti);
    initDecorSpr(sprVicStar, texVicStar);
    initDecorSpr(sprVicShine, texVicShine);
    initDecorSpr(sprVicPhao, texVicPhao);

    initDecorSpr(sprGoTitle, texGoTitle);
    initDecorSpr(sprGoSkull, texGoSkull);
    initDecorSpr(sprGoShield, texGoShield);
    initDecorSpr(sprGoBroken, texGoBroken);
    initDecorSpr(sprGoDust, texGoDust);
    initDecorSpr(sprGoSadStar, texGoSad);
    initDecorSpr(sprGoFirework, texGoFirework);
    initDecorSpr(sprGoCoin, texGoCoin);
    initDecorSpr(sprGoHead, texGoHead);
    initDecorSpr(sprGoLeaf, texGoLeaf);

    if (bgMusic.openFromFile(PathUtils::resolveAsset("assets/audio/music/bgm.wav"))) {
        bgMusic.setLoop(true);
        bgMusic.setVolume(30.0f);
        if (isMusicOn) bgMusic.play();
    }
}

void Game::updateTheme() {
    if (isDarkTheme) {
        colorBg = sf::Color(45, 54, 74);
        colorGrid = sf::Color(168, 179, 195, 60);
        settingsBox.setFillColor(sf::Color(59, 67, 86, 240));
        settingsBox.setOutlineColor(sf::Color(168, 179, 195, 100));
    } else {
        colorBg = sf::Color(240, 244, 248);
        colorGrid = sf::Color(45, 54, 74, 60);
        settingsBox.setFillColor(sf::Color(255, 255, 255, 240));
        settingsBox.setOutlineColor(sf::Color(168, 179, 195, 150));
    }

    sf::Color textFill = isDarkTheme ? sf::Color(40, 40, 40) : sf::Color(240, 240, 240);
    sf::Color textOut = isDarkTheme ? sf::Color(240, 240, 240) : sf::Color(20, 20, 20);

    auto applyTextTheme = [&](sf::Text& txt) {
        txt.setFillColor(textFill);
        txt.setOutlineColor(textOut);
        txt.setOutlineThickness(2.5f);
    };

    applyTextTheme(titleText);
    applyTextTheme(labelFormat);
    applyTextTheme(labelTheme);
    applyTextTheme(labelDiff);
    applyTextTheme(labelMusic);
    applyTextTheme(overlayText);

    sf::Color normalFill = isDarkTheme ? sf::Color(240, 240, 240) : sf::Color(40, 40, 40);

    auto applyNormalStyle = [&](sf::Text& txt) {
        txt.setFillColor(normalFill);
        txt.setOutlineThickness(0.0f);
    };

    applyNormalStyle(textMatchFormat);
    applyNormalStyle(textXCount);
    applyNormalStyle(textOCount);
    applyNormalStyle(statusText);

    textScoreX.setOutlineColor(textOut);
    textScoreX.setOutlineThickness(2.5f);
    textScoreO.setOutlineColor(textOut);
    textScoreO.setOutlineThickness(2.5f);
}

void Game::updateSettingsUI() {
    if (aiDifficulty == 0) btnSetDiff.label.setString("EASY");
    else if (aiDifficulty == 1) btnSetDiff.label.setString("NORMAL");
    else if (aiDifficulty == 2) btnSetDiff.label.setString("HARD");
    else btnSetDiff.label.setString("HARDCORE");

    sf::FloatRect diffBounds = btnSetDiff.label.getLocalBounds();
    btnSetDiff.label.setOrigin(diffBounds.width / 2.0f, diffBounds.top + diffBounds.height / 2.0f);

    std::string shortFmt = "BO1";
    if (match.getFormat() == MatchFormat::BO3) shortFmt = "BO3";
    else if (match.getFormat() == MatchFormat::BO5) shortFmt = "BO5";

    btnSetFormat.label.setString(shortFmt);
    sf::FloatRect formatBounds = btnSetFormat.label.getLocalBounds();
    btnSetFormat.label.setOrigin(formatBounds.width / 2.0f, formatBounds.top + formatBounds.height / 2.0f);

    if (isMusicOn) {
        btnIconMusic.setLogoTexture(texLogoMusicOn);
    } else {
        btnIconMusic.setLogoTexture(texLogoMusicOff);
    }
}

void Game::initUI() {
    sf::Color txtCol(214, 115, 53);

    loadingText.setFont(font);
    loadingText.setString("Loading game...");
    loadingText.setCharacterSize(40);
    loadingText.setFillColor(sf::Color::White);
    loadingText.setOutlineColor(sf::Color::Black);
    loadingText.setOutlineThickness(3.0f);
    sf::FloatRect lBounds = loadingText.getLocalBounds();
    loadingText.setOrigin(lBounds.left + lBounds.width / 2.0f, lBounds.top + lBounds.height / 2.0f);
    loadingText.setPosition(1280.0f / 2.0f, 720.0f / 2.0f - 50.0f);

    titleText.setFont(font);
    titleText.setString("Co Caro Game");
    titleText.setCharacterSize(60);
    sf::FloatRect bounds = titleText.getLocalBounds();
    titleText.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    titleText.setPosition(1280.0f / 2.0f, 130.0f);

    float scaleMenu = 1.0f;
    float targetW = texExitNorm.getSize().x * scaleMenu;
    float targetH = texExitNorm.getSize().y * scaleMenu;

    btnSpritePlay.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoPlay, "PLAY GAME", pixelFont, 12, txtCol, 640.0f, 260.0f, scaleMenu);
    btnSpritePlay.setFixedWidth(targetW);

    btnSpriteSettings.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoSetting, "SETTINGS", pixelFont, 12, txtCol, 640.0f, 350.0f, scaleMenu);
    btnSpriteSettings.setFixedWidth(targetW);

    btnSpriteHelp.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoHelp, "HOW TO PLAY", pixelFont, 12, txtCol, 640.0f, 440.0f, scaleMenu);
    btnSpriteHelp.setFixedWidth(targetW);

    btnSpriteExit.init(texExitNorm, texExitHover, 640.0f, 530.0f, scaleMenu);
    btnSpriteExit.setFixedSize(targetW, targetH);

    btnSpritePvE.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoSingle, "SINGLEPLAYER", pixelFont, 12, txtCol, 640.0f, 260.0f, scaleMenu);
    btnSpritePvE.setFixedWidth(targetW);

    btnSpritePvP.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoMulti, "MULTIPLAYER", pixelFont, 12, txtCol, 640.0f, 350.0f, scaleMenu);
    btnSpritePvP.setFixedWidth(targetW);

    btnSpriteLoad.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoSave, "LOAD GAME", pixelFont, 12, txtCol, 640.0f, 530.0f, scaleMenu);
    btnSpriteLoad.setFixedWidth(targetW);

    settingsBox.setSize(sf::Vector2f(700.0f, 450.0f));
    settingsBox.setOrigin(350.0f, 225.0f);
    settingsBox.setPosition(1280.0f / 2.0f, 720.0f / 2.0f + 50.0f);
    settingsBox.setOutlineThickness(3.0f);

    float leftColX = 1280.0f / 2.0f - 260.0f;
    float rightColX = 1280.0f / 2.0f + 260.0f;

    auto initLabel = [&](sf::Text& txt, const std::string& str, float y) {
        txt.setFont(font);
        txt.setString(str);
        txt.setCharacterSize(30);
        sf::FloatRect b = txt.getLocalBounds();
        txt.setOrigin(b.left, b.top + b.height / 2.0f);
        txt.setPosition(leftColX, y);
    };

    initLabel(labelFormat, "Match Format:", 250.0f);
    initLabel(labelTheme, "Theme:", 330.0f);
    initLabel(labelDiff, "Difficulty:", 410.0f);
    initLabel(labelMusic, "BGM:", 490.0f);

    std::string shortFmt = "BO1";
    if (match.getFormat() == MatchFormat::BO3) shortFmt = "BO3";
    else if (match.getFormat() == MatchFormat::BO5) shortFmt = "BO5";

    btnSetFormat.initText(texLessLongEmptyNorm, texLessLongEmptyHover, shortFmt, pixelFont, 12, txtCol, rightColX - 90.0f, 250.0f, 1.4f);

    themeToggle.init(texThemeDark, texThemeLight, rightColX, 330.0f, pixelFont, "");
    themeToggle.setPositionRightAt(rightColX, 330.0f);
    themeToggle.setState(isDarkTheme);

    btnSetDiff.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "NORMAL", pixelFont, 12, txtCol, rightColX - 90.0f, 410.0f, 1.4f);

    musicToggle.init(texSwitchOn, texSwitchOff, rightColX, 490.0f, pixelFont, "");
    musicToggle.setPositionRightAt(rightColX, 490.0f);
    musicToggle.setState(isMusicOn);

    btnSpriteSetLoad.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoSave, "LOAD GAME", pixelFont, 11, txtCol, 1280.0f / 2.0f - 160.0f, 570.0f, 1.0f);
    btnSpriteSetLoad.setFixedWidth(targetW);

    btnSpriteSetExit.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoHome, "BACK to MAIN MENU", pixelFont, 11, txtCol, 1280.0f / 2.0f + 160.0f, 570.0f, 1.0f);
    btnSpriteSetExit.setFixedWidth(targetW);
    btnSpriteSetExit.label.move(-3.0f, 0.0f);

    btnAddNew.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "CREATE NEW SAVE", pixelFont, 12, txtCol, 1280.0f / 2.0f, 190.0f, 1.4f);

    btnConfirmOverwriteYes.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "YES, OVERWRITE", pixelFont, 10, txtCol, 1280.0f / 2.0f - 110.0f, 720.0f / 2.0f + 60.0f, 1.2f);
    btnConfirmOverwriteNo.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "NO", pixelFont, 10, txtCol, 1280.0f / 2.0f + 110.0f, 720.0f / 2.0f + 60.0f, 1.2f);

    fileInputText.setFont(pixelFont);
    fileInputText.setCharacterSize(14);
    fileInputText.setFillColor(sf::Color::Black);

    float scaleRPS = 1.4f;
    btnRPSRock.init(texRPSRockNorm, texRPSRockHover, 1280.0f / 2.0f - 240.0f, 720.0f / 2.0f + 40.0f, scaleRPS);
    btnRPSScissors.init(texRPSScissorsNorm, texRPSScissorsHover, 1280.0f / 2.0f, 720.0f / 2.0f + 40.0f, scaleRPS);
    btnRPSPaper.init(texRPSPaperNorm, texRPSPaperHover, 1280.0f / 2.0f + 240.0f, 720.0f / 2.0f + 40.0f, scaleRPS);

    btnPickX.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "YOU FIRST (X)", pixelFont, 12, txtCol, 1280.0f / 2.0f - 180.0f, 720.0f / 2.0f + 140.0f, 2.25f);
    btnPickO.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "BOT FIRST (O)", pixelFont, 12, txtCol, 1280.0f / 2.0f + 180.0f, 720.0f / 2.0f + 140.0f, 2.25f);

    sprRPSPlayerChoice.setScale(1.5f, 1.5f);
    sprRPSBotChoice.setScale(1.5f, 1.5f);
    sprRPSPlayerChoice.setPosition(1280.0f / 2.0f - 200.0f, 720.0f / 2.0f - 40.0f);
    sprRPSBotChoice.setPosition(1280.0f / 2.0f + 200.0f, 720.0f / 2.0f - 40.0f);

    float lCX = 160.0f;
    float rCX = 1110.0f;

    btnSpriteGoSave.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoSave, "SAVE GAME", pixelFont, 11, txtCol, rCX, 440.0f, 1.0f);
    btnSpriteGoSave.setFixedWidth(targetW);

    btnSpriteGoAgain.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoPlay, "PLAY AGAIN", pixelFont, 11, txtCol, rCX, 510.0f, 1.0f);
    btnSpriteGoAgain.setFixedWidth(targetW);

    btnSpriteGoHome.initTextAndLogo(texLongEmptyNorm, texLongEmptyHover, texLogoHome, "BACK to MAIN MENU", pixelFont, 11, txtCol, rCX, 580.0f, 1.0f);
    btnSpriteGoHome.setFixedWidth(targetW);
    btnSpriteGoHome.label.move(-3.0f, 0.0f);

    float sqScale = 0.6f;
    btnIconSettings.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoSetting, lCX - 35.0f, 70.0f, sqScale);
    btnIconHelp.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoHelp, lCX + 35.0f, 70.0f, sqScale);

    btnIconHome.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoHome, 1280.0f - 160.0f - 35.0f, 70.0f, sqScale);
    btnIconMusic.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoMusicOn, 1280.0f - 160.0f + 35.0f, 70.0f, sqScale);

    btnIconUndo.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoUndo, 1280.0f - 160.0f - 35.0f, 620.0f, sqScale);
    btnIconHint.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoHint, 1280.0f - 160.0f + 35.0f, 620.0f, sqScale);
    btnIconBack.init(texSquareEmptyNorm, texSquareEmptyHover, texLogoBack, 100.0f, 80.0f, sqScale);

    btnConfirmSaveYes.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "SAVE GAME", pixelFont, 10, txtCol, 1280.0f / 2.0f - 180.0f, 720.0f / 2.0f + 80.0f, 1.2f);
    btnConfirmSaveNo.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "QUIT", pixelFont, 10, txtCol, 1280.0f / 2.0f, 720.0f / 2.0f + 80.0f, 1.2f);
    btnConfirmCancel.initText(texLessLongEmptyNorm, texLessLongEmptyHover, "CANCEL", pixelFont, 10, txtCol, 1280.0f / 2.0f + 180.0f, 720.0f / 2.0f + 80.0f, 1.2f);

    textTimer.setFont(font);
    textTimer.setCharacterSize(65);
    textTurnTimer.setFont(font);
    textTurnTimer.setCharacterSize(24);
    textXCount.setFont(font);
    textXCount.setCharacterSize(22);
    textOCount.setFont(font);
    textOCount.setCharacterSize(22);

    textUndoX.setFont(font);
    textUndoX.setCharacterSize(22);
    textUndoO.setFont(font);
    textUndoO.setCharacterSize(22);

    statusText.setFont(font);
    statusText.setCharacterSize(26);

    textMatchFormat.setFont(font);
    textMatchFormat.setCharacterSize(26);
    textScoreX.setFont(font);
    textScoreX.setCharacterSize(30);
    textScoreO.setFont(font);
    textScoreO.setCharacterSize(30);

    overlayText.setFont(font);
    overlayText.setCharacterSize(34);
    helpScreen.init(font);

    refreshSaveList();
    updateTheme();
    updateSettingsUI();
}

void Game::refreshSaveList() {
    saveFilenames.clear();
    btnSaveList.clear();

    std::ifstream in(PathUtils::getSavesManifestPath());
    std::string name;
    while (std::getline(in, name)) {
        if (!name.empty()) {
            saveFilenames.push_back(name);
        }
    }
    in.close();

    float startY = 250.0f;

    if (saveFilenames.empty()) {
        Button btn;
        btn.init("- EMPTY LIST -", pixelFont, 12, sf::Color(150, 150, 150), sf::Color(150, 150, 150));
        btn.setFixedSize(400.0f, 45.0f);
        btn.setPositionCenterAt(1280.0f / 2.0f, startY);
        btnSaveList.push_back(btn);

        saveFilenames.push_back("EMPTY_LIST");
    } else {
        sf::Color textNorm = isDarkTheme ? sf::Color::White : sf::Color::Black;
        sf::Color textHover(214, 115, 53);
        sf::Color btnBgNormal = isDarkTheme ? sf::Color(59, 67, 86, 255) : sf::Color(255, 255, 255, 255);
        sf::Color btnBgHover = isDarkTheme ? sf::Color(75, 85, 110, 255) : sf::Color(230, 235, 240, 255);
        sf::Color btnOutline = isDarkTheme ? sf::Color(168, 179, 195, 100) : sf::Color(168, 179, 195, 150);

        for (size_t i = 0; i < saveFilenames.size(); i++) {
            Button btn;
            btn.init(saveFilenames[i], pixelFont, 12, textNorm, textHover);
            btn.setFixedSize(400.0f, 45.0f);
            btn.setPositionCenterAt(1280.0f / 2.0f, startY + i * 55.0f);
            btn.setBgColors(btnBgNormal, btnBgHover);
            btn.setOutlineColor(btnOutline);
            btnSaveList.push_back(btn);
        }
    }
}
