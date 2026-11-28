#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
private:
    sf::Text text;
    sf::ConvexShape box;
    sf::Color normalTextColor;
    sf::Color hoverTextColor;
    sf::Color normalBgColor;
    sf::Color hoverBgColor;
    int alignMode;
    float fixedWidth;
    float fixedHeight;
    sf::Vector2f basePos;

    void updateBox();

public:
    Button();
    void init(const std::string& str, sf::Font& font, int size, sf::Color textNormal, sf::Color textHover);
    void setText(const std::string& str);
    void setFixedSize(float w, float h);
    void setNormalColor(sf::Color color);
    void setBgColors(sf::Color normalBg, sf::Color hoverBg);
    void setOutlineColor(sf::Color outlineCol);
    void setPositionCentered(float windowWidth, float y);
    void setPositionCenterAt(float x, float y);
    void setPositionLeftAt(float x, float y);
    void setPositionRightAt(float x, float y);
    void setPosition(float x, float y);
    void handleHover(int mouseX, int mouseY, sf::RenderWindow& window);
    bool isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;
};

class ToggleSwitch {
private:
    sf::Sprite sprite;
    const sf::Texture* texOn;
    const sf::Texture* texOff;
    bool state;
    sf::Text labelText;

public:
    ToggleSwitch();
    void init(const sf::Texture& tOn, const sf::Texture& tOff, float x, float y, sf::Font& font, const std::string& label);
    void setState(bool s);
    void setPositionLeftAt(float x, float y);
    void setPositionRightAt(float x, float y);
    bool getState() const;
    bool isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;
};

class SpriteButton {
private:
    sf::Sprite sprite;
    const sf::Texture* texNormal;
    const sf::Texture* texHover;

public:
    SpriteButton();
    void init(const sf::Texture& tNormal, const sf::Texture& tHover, float x, float y);
    void setTextures(const sf::Texture& tNormal, const sf::Texture& tHover);
    void setPosition(float x, float y);
    void handleHover(int mouseX, int mouseY, sf::RenderWindow& window);
    bool isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;
};

struct ImageButton {
    sf::Sprite sprite;
    sf::Texture* texNormal;
    sf::Texture* texHover;
    bool isHovered;

    sf::Text label;
    bool hasText;
    sf::Color normalTextColor;

    sf::Sprite logo;
    bool hasLogo;
    float iconOffset;

    ImageButton();

    void init(sf::Texture& tNorm, sf::Texture& tHover, float x, float y, float scale = 1.0f);
    void initTextAndLogo(sf::Texture& tNorm, sf::Texture& tHover, sf::Texture& logoTex, const std::string& str, sf::Font& font, int charSize, sf::Color tCol, float x, float y, float scale = 1.0f);
    void initText(sf::Texture& tNorm, sf::Texture& tHover, const std::string& str, sf::Font& font, int charSize, sf::Color tCol, float x, float y, float scale = 1.0f);
    void setTextures(sf::Texture& tNorm, sf::Texture& tHover);
    void setFixedWidth(float w);
    void setFixedSize(float w, float h);
    void updatePositions(float x, float y);
    void handleHover(int mouseX, int mouseY, const sf::RenderWindow& window);
    bool isClicked(int mouseX, int mouseY, const sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;
};

struct SquareIconButton {
    sf::Sprite bgSprite;
    sf::Sprite logoSprite;
    sf::Texture* texNormal;
    sf::Texture* texHover;
    bool isHovered;

    SquareIconButton();

    void init(sf::Texture& bgNorm, sf::Texture& bgHover, sf::Texture& logoTex, float x, float y, float scale = 1.0f);
    void setLogoTexture(sf::Texture& logoTex);
    void handleHover(int mouseX, int mouseY, const sf::RenderWindow& window);
    bool isClicked(int mouseX, int mouseY, const sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;
};
