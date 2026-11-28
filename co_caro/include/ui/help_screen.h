#pragma once

#include <SFML/Graphics.hpp>
#include "core/constants.h"
#include "ui/button.h"

class HelpScreen {
private:
    sf::Text title;
    sf::Text content;

public:
    HelpScreen();
    void init(sf::Font& font);
    void handleHover(int mouseX, int mouseY, sf::RenderWindow& window);
    bool isBackClicked(int mouseX, int mouseY, sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window, sf::Color colorText) const;
};
