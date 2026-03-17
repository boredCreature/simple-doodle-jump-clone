#include "Platform.hpp"
#include "constatns.hpp"

Platform::Platform(float x, float y) {
    rect.setSize(sf::Vector2f(Constants::PLATFORM_WIDTH,Constants::PLATFORM_HEIGHT));
    rect.setFillColor(sf::Color::Blue);
    rect.setPosition(x, y);
}



void Platform::update(float dt) {

}

void Platform::render(sf::RenderWindow& window) {
    window.draw(rect);
}

sf::FloatRect Platform::getBounds() {
    return rect.getGlobalBounds();
}

void Platform::move(float x, float y) {
    rect.move(sf::Vector2f(x, y));
}


sf::Vector2f Platform::getPosition() {
    return rect.getPosition();
}

float Platform::getWidth() {
    return rect.getSize().x;
}

void Platform::setPosition(float x, float y) {
    rect.setPosition(sf::Vector2f(x, y));
}

