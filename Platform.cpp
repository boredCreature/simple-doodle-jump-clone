#include "Platform.hpp"
#include "Player.hpp"
#include "constatns.hpp"
#include "Spring.hpp"
#include <iostream>

Platform::Platform(float x, float y) {
    rect.setSize(sf::Vector2f(Constants::PLATFORM_WIDTH,Constants::PLATFORM_HEIGHT));
    rect.setFillColor(sf::Color::Blue);
    rect.setPosition(x, y);
}

Platform::~Platform() {

}


void Platform::update(float dt) {

}

void Platform::render(sf::RenderWindow& window) {
    window.draw(rect);
    if (spring != nullptr)
        spring->render(window);
}

void Platform::onLandPlayer(Player& player) {
    player.jump();
}

sf::FloatRect Platform::getBounds() {
    return rect.getGlobalBounds();
}

void Platform::move(float x, float y) {
    rect.move(sf::Vector2f(x, y));
    if (spring != nullptr) {
        spring->move(x, y);
    }
}

void Platform::reset() {
    if (spring != nullptr) {
        spring->reset();
    }
    
}

void Platform::setOnSpring() {
    float springX = getBounds().left + getBounds().width / 2.f;
    float springY = getBounds().top - 30.f;
    spring = new Spring(springX, springY);

}

void Platform::handleSpringCollision(Player& player) {
    if (spring != nullptr) {
        spring->handleCollision(player);
    }
}


sf::Vector2f Platform::getPosition() {
    return rect.getPosition();
}

float Platform::getWidth() {
    return rect.getSize().x;
}

void Platform::setPosition(float x, float y) {
    rect.setPosition(sf::Vector2f(x, y));

    if (spring != nullptr) {
        float springX = getBounds().left + getBounds().width / 2.f;
        float springY = getBounds().top - getBounds().height / 2.f;
        spring->setPosition(springX, springY);

    }
}

void Platform::setColor(sf::Color color) {
    rect.setFillColor(color);
}

