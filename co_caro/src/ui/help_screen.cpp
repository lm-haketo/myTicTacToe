#include "ui/help_screen.h"

#include <string>

HelpScreen::HelpScreen() {}

void HelpScreen::init(sf::Font& font) {
    title.setFont(font);
    title.setString("HOW TO PLAY");
    title.setCharacterSize(40);

    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.left + titleBounds.width / 2.0f,
                    titleBounds.top + titleBounds.height / 2.0f);
    title.setPosition(static_cast<float>(WINDOW_WIDTH) / 2.0f,
                      static_cast<float>(WINDOW_HEIGHT) / 2.0f - 240.0f);

    content.setFont(font);
    std::string text =
        "Game Rules:\n"
        "- Supports 2-Player (PvP) and vs Bot (PvE) modes.\n"
        "  You can customize the match format, difficulty, and theme.\n"
        "- In PvP mode:\n"
        "  + Player 1 uses the keyboard (WASD) to move, press Enter/Space to\n"
        "    place a piece.\n"
        "  + Player 2 uses the mouse to place pieces.\n"
        "- In PvE mode: The player can use both keyboard and mouse to play.\n\n"
        "- The first player always plays as X.\n"
        "- Connect 5 consecutive pieces in a row, column, or diagonal to win.\n\n"
        "- During the game, you can press Esc or open Settings to\n"
        "  change the difficulty or adjust the theme.\n\n"
        "                      Have fun playing the game! - GLHF ^^";

    content.setString(text);
    content.setCharacterSize(22);
    content.setPosition(static_cast<float>(WINDOW_WIDTH) / 2.0f - 400.0f,
                        static_cast<float>(WINDOW_HEIGHT) / 2.0f - 160.0f);
}

void HelpScreen::handleHover(int, int, sf::RenderWindow&) {}

bool HelpScreen::isBackClicked(int, int, sf::RenderWindow&) const {
    return false;
}

void HelpScreen::draw(sf::RenderWindow& window, sf::Color colorText) const {
    sf::Text t = title;
    t.setFillColor(colorText);
    window.draw(t);

    sf::Text c = content;
    c.setFillColor(colorText);
    window.draw(c);
}
