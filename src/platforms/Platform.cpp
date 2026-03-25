#include "platforms/Platform.hpp"
#include "entities/Player.hpp"
#include "config/Constatns.hpp"
#include "entities/Spring.hpp"
#include <iostream>

Platform::Platform(float x, float y) {
    texture.loadFromFile("assets/normal_platform.png");
    sprite.setTexture(texture);
    float scaleX = Constants::PLATFORM_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::PLATFORM_HEIGHT / sprite.getLocalBounds().height;
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(x, y);
}

Platform::~Platform() {

}


void Platform::update(float dt) {

}

void Platform::render(sf::RenderWindow& window) {
    window.draw(sprite);
    if (spring != nullptr)
        spring->render(window);
}

void Platform::onLandPlayer(Player& player) {
    player.jump();
}

sf::FloatRect Platform::getBounds() {
    return sprite.getGlobalBounds();
}

void Platform::move(float x, float y) {
    sprite.move(sf::Vector2f(x, y));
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
    float springY = getBounds().top - Constants::SPRING_HEIGHT / 2.f;
    spring = new Spring(springX, springY);

}

void Platform::handleSpringCollision(Player& player) {
    if (spring != nullptr) {
        spring->handleCollision(player);
    }
}


sf::Vector2f Platform::getPosition() {
    return sprite.getPosition();
}

float Platform::getWidth() {
    return texture.getSize().x;
}

void Platform::setPosition(float x, float y) {
    sprite.setPosition(sf::Vector2f(x, y));

    if (spring != nullptr) {
        float springX = getBounds().left + getBounds().width / 2.f;
        float springY = getBounds().top - getBounds().height / 2.f;
        spring->setPosition(springX, springY);

    }
}


