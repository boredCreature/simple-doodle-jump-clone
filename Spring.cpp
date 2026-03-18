#include "Spring.hpp"
#include "Player.hpp"
#include <iostream>

Spring::Spring(float x, float y) {
    rect.setSize(sf::Vector2f(20.f, 30.f));
    rect.setFillColor(sf::Color::Yellow);
    rect.setPosition(x, y);
    rect.setOrigin(
        getLocalBounds().left + getLocalBounds().width / 2.f,
        getLocalBounds().top + getLocalBounds().height / 2.f
    );
    
}

void Spring::move(float x, float y) {
    rect.move(sf::Vector2f(x, y));
}


void Spring::render(sf::RenderWindow& window) {
    window.draw(rect);
}

void Spring::handleCollision(Player& player) {
    bool isColliding = getBounds().intersects(player.getBounds());

    if (isColliding && !wasColliding) {
        std::cout << "intersection happend" << std::endl;
        player.springJump();
    }

    wasColliding = isColliding;
}

void Spring::reset() {
    wasColliding = false;
}

sf::FloatRect Spring::getLocalBounds() {
    return rect.getLocalBounds();
}


sf::FloatRect Spring::getBounds() {
    return rect.getGlobalBounds();
}


void Spring::setPosition(float x, float y) {
    rect.setPosition(sf::Vector2f(x, y));
} 
