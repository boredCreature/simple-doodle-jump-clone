#include "Utils.hpp"
#include "constatns.hpp"

void centerTextOrigin(sf::Text& text) {
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(
        textBounds.left + textBounds.width / 2.f,
        textBounds.top + textBounds.height / 2.f
    );
}