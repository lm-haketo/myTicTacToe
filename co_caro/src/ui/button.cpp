#include "ui/button.h"

#include <cmath>

namespace {
sf::ConvexShape createRoundedRectBtn(float width, float height, float radius) {
    sf::ConvexShape shape;
    int pointsPerCorner = 10;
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

Button::Button() : alignMode(0), fixedWidth(0.0f), fixedHeight(0.0f), basePos(0.0f, 0.0f) {
    normalBgColor = sf::Color(60, 50, 45, 200);
    hoverBgColor = sf::Color(100, 80, 65, 255);
}

void Button::setFixedSize(float w, float h) {
    fixedWidth = w;
    fixedHeight = h;
    updateBox();
}

void Button::updateBox() {
    sf::FloatRect bounds = text.getLocalBounds();
    float width = (fixedWidth > 0.0f) ? fixedWidth : (bounds.width + 50.0f);
    float height = (fixedHeight > 0.0f) ? fixedHeight : (bounds.height + 24.0f);

    if (fixedWidth <= 0.0f && width < 140.0f) width = 140.0f;

    box = createRoundedRectBtn(width, height, 12.0f);
    box.setFillColor(normalBgColor);
    box.setOutlineThickness(3.0f);
    box.setOutlineColor(sf::Color(150, 120, 90));

    float boxCenterX = basePos.x;
    if (alignMode == 1) {
        box.setOrigin(0.0f, height / 2.0f);
        boxCenterX = basePos.x + width / 2.0f;
    } else if (alignMode == 2) {
        box.setOrigin(width, height / 2.0f);
        boxCenterX = basePos.x - width / 2.0f;
    } else {
        box.setOrigin(width / 2.0f, height / 2.0f);
        boxCenterX = basePos.x;
    }
    box.setPosition(basePos.x, basePos.y);

    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(boxCenterX, basePos.y);
}

void Button::init(const std::string& str, sf::Font& font, int size, sf::Color textNormal, sf::Color textHover) {
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(size);
    normalTextColor = textNormal;
    hoverTextColor = textHover;
    text.setFillColor(normalTextColor);
    updateBox();
}

void Button::setText(const std::string& str) {
    text.setString(str);
    updateBox();
}

void Button::setNormalColor(sf::Color color) {
    normalTextColor = color;
    text.setFillColor(normalTextColor);
}

void Button::setBgColors(sf::Color normalBg, sf::Color hoverBg) {
    normalBgColor = normalBg;
    hoverBgColor = hoverBg;
    box.setFillColor(normalBgColor);
}

void Button::setOutlineColor(sf::Color outlineCol) {
    box.setOutlineColor(outlineCol);
}

void Button::setPositionCentered(float windowWidth, float y) {
    alignMode = 0;
    basePos = sf::Vector2f(windowWidth / 2.0f, y);
    updateBox();
}

void Button::setPositionCenterAt(float x, float y) {
    alignMode = 0;
    basePos = sf::Vector2f(x, y);
    updateBox();
}

void Button::setPositionLeftAt(float x, float y) {
    alignMode = 1;
    basePos = sf::Vector2f(x, y);
    updateBox();
}

void Button::setPositionRightAt(float x, float y) {
    alignMode = 2;
    basePos = sf::Vector2f(x, y);
    updateBox();
}

void Button::setPosition(float x, float y) {
    basePos = sf::Vector2f(x, y);
    updateBox();
}

void Button::handleHover(int mouseX, int mouseY, sf::RenderWindow& window) {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    if (box.getGlobalBounds().contains(mousePos)) {
        text.setFillColor(hoverTextColor);
        box.setFillColor(hoverBgColor);
    } else {
        text.setFillColor(normalTextColor);
        box.setFillColor(normalBgColor);
    }
}

bool Button::isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    return box.getGlobalBounds().contains(mousePos);
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(box);
    window.draw(text);
}

ToggleSwitch::ToggleSwitch() : texOn(nullptr), texOff(nullptr), state(true) {}

void ToggleSwitch::init(const sf::Texture& tOn, const sf::Texture& tOff, float x, float y, sf::Font& font, const std::string& label) {
    texOn = &tOn;
    texOff = &tOff;
    state = true;

    sprite.setTexture(*texOn);
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);

    float targetWidth = 84.0f;
    float targetHeight = 54.0f;
    sprite.setScale(targetWidth / bounds.width, targetHeight / bounds.height);

    sprite.setPosition(x, y);

    labelText.setFont(font);
    labelText.setString(label);
    labelText.setCharacterSize(24);
    labelText.setFillColor(sf::Color::White);

    sf::FloatRect lBounds = labelText.getLocalBounds();
    labelText.setOrigin(lBounds.left + lBounds.width / 2.0f, lBounds.top + lBounds.height / 2.0f);
    labelText.setPosition(x, y - 50.0f);
}

void ToggleSwitch::setPositionLeftAt(float x, float y) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.left, bounds.top + bounds.height / 2.0f);
    sprite.setPosition(x, y);

    sf::FloatRect lBounds = labelText.getLocalBounds();
    labelText.setOrigin(lBounds.left, lBounds.top + lBounds.height / 2.0f);
    labelText.setPosition(x, y - 50.0f);
}

void ToggleSwitch::setPositionRightAt(float x, float y) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.left + bounds.width, bounds.top + bounds.height / 2.0f);
    sprite.setPosition(x, y);

    sf::FloatRect lBounds = labelText.getLocalBounds();
    labelText.setOrigin(lBounds.left + lBounds.width, lBounds.top + lBounds.height / 2.0f);
    labelText.setPosition(x, y - 50.0f);
}

void ToggleSwitch::setState(bool s) {
    state = s;
    sprite.setTexture(state ? *texOn : *texOff);
}

bool ToggleSwitch::getState() const {
    return state;
}

bool ToggleSwitch::isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    return sprite.getGlobalBounds().contains(mousePos);
}

void ToggleSwitch::draw(sf::RenderWindow& window) const {
    window.draw(labelText);
    window.draw(sprite);
}

SpriteButton::SpriteButton() : texNormal(nullptr), texHover(nullptr) {}

void SpriteButton::init(const sf::Texture& tNormal, const sf::Texture& tHover, float x, float y) {
    texNormal = &tNormal;
    texHover = &tHover;
    sprite.setTexture(*texNormal);
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);

    float targetSize = 54.0f;
    sprite.setScale(targetSize / bounds.width, targetSize / bounds.height);

    sprite.setPosition(x, y);
}

void SpriteButton::setTextures(const sf::Texture& tNormal, const sf::Texture& tHover) {
    texNormal = &tNormal;
    texHover = &tHover;
    sprite.setTexture(*texNormal);
}

void SpriteButton::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void SpriteButton::handleHover(int mouseX, int mouseY, sf::RenderWindow& window) {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    if (sprite.getGlobalBounds().contains(mousePos)) sprite.setTexture(*texHover);
    else sprite.setTexture(*texNormal);
}

bool SpriteButton::isClicked(int mouseX, int mouseY, sf::RenderWindow& window) const {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    return sprite.getGlobalBounds().contains(mousePos);
}

void SpriteButton::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

ImageButton::ImageButton()
    : texNormal(nullptr),
      texHover(nullptr),
      isHovered(false),
      hasText(false),
      normalTextColor(sf::Color::White),
      hasLogo(false),
      iconOffset(35.0f) {}

void ImageButton::init(sf::Texture& tNorm, sf::Texture& tHover, float x, float y, float scale) {
    texNormal = &tNorm;
    texHover = &tHover;
    sprite.setTexture(tNorm);
    sprite.setScale(scale, scale);
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
    sprite.setPosition(x, y);
    isHovered = false;
    hasText = false;
    hasLogo = false;
}

void ImageButton::initTextAndLogo(sf::Texture& tNorm, sf::Texture& tHover, sf::Texture& logoTex, const std::string& str, sf::Font& font, int charSize, sf::Color tCol, float x, float y, float scale) {
    init(tNorm, tHover, x, y, scale);

    hasLogo = true;
    logo.setTexture(logoTex);
    sf::FloatRect logoBounds = logo.getLocalBounds();
    logo.setOrigin(logoBounds.width / 2.0f, logoBounds.height / 2.0f);

    hasText = true;
    normalTextColor = tCol;
    label.setFont(font);
    label.setString(str);
    label.setCharacterSize(charSize);
    label.setFillColor(tCol);
    label.setOutlineColor(sf::Color(40, 40, 40));
    label.setOutlineThickness(1.0f);

    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(0.0f, textBounds.top + textBounds.height / 2.0f);

    updatePositions(x, y);
}

void ImageButton::initText(sf::Texture& tNorm, sf::Texture& tHover, const std::string& str, sf::Font& font, int charSize, sf::Color tCol, float x, float y, float scale) {
    init(tNorm, tHover, x, y, scale);

    hasLogo = false;
    hasText = true;
    normalTextColor = tCol;
    label.setFont(font);
    label.setString(str);
    label.setCharacterSize(charSize);
    label.setFillColor(tCol);
    label.setOutlineColor(sf::Color(40, 40, 40));
    label.setOutlineThickness(1.0f);

    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);

    updatePositions(x, y);
}

void ImageButton::setTextures(sf::Texture& tNorm, sf::Texture& tHover) {
    texNormal = &tNorm;
    texHover = &tHover;
    sprite.setTexture(isHovered ? *texHover : *texNormal);
}

void ImageButton::setFixedWidth(float w) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    if (bounds.width > 0) {
        float s = w / bounds.width;
        sprite.setScale(s, s);
        updatePositions(sprite.getPosition().x, sprite.getPosition().y);
    }
}

void ImageButton::setFixedSize(float w, float h) {
    sf::FloatRect bounds = sprite.getLocalBounds();
    if (bounds.width > 0 && bounds.height > 0) {
        sprite.setScale(w / bounds.width, h / bounds.height);
        updatePositions(sprite.getPosition().x, sprite.getPosition().y);
    }
}

void ImageButton::updatePositions(float x, float y) {
    sprite.setPosition(x, y);
    sf::FloatRect bgBounds = sprite.getGlobalBounds();

    if (hasLogo) {
        float targetH = bgBounds.height * 0.55f;
        sf::FloatRect logoBounds = logo.getLocalBounds();
        if (logoBounds.height > 0) {
            float s = targetH / logoBounds.height;
            logo.setScale(s, s);
        }

        float logoX = bgBounds.left + 45.0f;
        logo.setPosition(logoX, y);

        if (hasText) {
            label.setPosition(logoX + 40.0f, y);
        }
    } else if (hasText) {
        sf::FloatRect textBounds = label.getLocalBounds();
        label.setOrigin(textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
        label.setPosition(x, y - 1.0f);
    }
}

void ImageButton::handleHover(int mouseX, int mouseY, const sf::RenderWindow& window) {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    isHovered = sprite.getGlobalBounds().contains(mousePos);
    sprite.setTexture(isHovered ? *texHover : *texNormal);

    if (hasText) {
        if (isHovered) label.setFillColor(sf::Color(255, 233, 120));
        else label.setFillColor(normalTextColor);
    }
}

bool ImageButton::isClicked(int mouseX, int mouseY, const sf::RenderWindow& window) const {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    return sprite.getGlobalBounds().contains(mousePos);
}

void ImageButton::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
    if (hasLogo) window.draw(logo);
    if (hasText) window.draw(label);
}

SquareIconButton::SquareIconButton() : texNormal(nullptr), texHover(nullptr), isHovered(false) {}

void SquareIconButton::init(sf::Texture& bgNorm, sf::Texture& bgHover, sf::Texture& logoTex, float x, float y, float scale) {
    texNormal = &bgNorm;
    texHover = &bgHover;

    bgSprite.setTexture(bgNorm);
    bgSprite.setScale(scale, scale);
    sf::FloatRect bgBounds = bgSprite.getLocalBounds();
    bgSprite.setOrigin(bgBounds.width / 2.0f, bgBounds.height / 2.0f);
    bgSprite.setPosition(x, y);

    logoSprite.setTexture(logoTex);
    sf::FloatRect logoBounds = logoSprite.getLocalBounds();
    logoSprite.setOrigin(logoBounds.width / 2.0f, logoBounds.height / 2.0f);
    logoSprite.setScale(scale * 1.3f, scale * 1.3f);
    logoSprite.setPosition(x, y);

    isHovered = false;
}

void SquareIconButton::setLogoTexture(sf::Texture& logoTex) {
    logoSprite.setTexture(logoTex);
}

void SquareIconButton::handleHover(int mouseX, int mouseY, const sf::RenderWindow& window) {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    isHovered = bgSprite.getGlobalBounds().contains(mousePos);
    bgSprite.setTexture(isHovered ? *texHover : *texNormal);
}

bool SquareIconButton::isClicked(int mouseX, int mouseY, const sf::RenderWindow& window) const {
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(mouseX, mouseY));
    return bgSprite.getGlobalBounds().contains(mousePos);
}

void SquareIconButton::draw(sf::RenderWindow& window) const {
    window.draw(bgSprite);
    window.draw(logoSprite);
}
