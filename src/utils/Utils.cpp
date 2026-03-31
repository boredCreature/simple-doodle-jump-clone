#include "utils/Utils.hpp"
#include "config/Constatns.hpp"

void Utils::centerTextOrigin(sf::Text& text) {
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(
        textBounds.left + textBounds.width / 2.f,
        textBounds.top + textBounds.height / 2.f
    );
}

void Utils::scaleSprite(sf::Sprite& sprite, float width, float height) {
    float scaleX = width / sprite.getGlobalBounds().width;
    sprite.setScale(scaleX, scaleX);
}