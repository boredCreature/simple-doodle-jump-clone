#include "enemies/Enemy.hpp"


Enemy::Enemy(sf::Vector2f postion) {
    
    sprite.setPosition(postion);
}

Enemy::~Enemy() {
    
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Enemy::move(float x, float y) {
    sprite.move(x, y);
}


sf::FloatRect Enemy::getSize() {
    return sprite.getGlobalBounds();
}

sf::Vector2f Enemy::getPosition() {
    return sprite.getPosition();
}

sf::FloatRect Enemy::getBounds() {
    return sprite.getGlobalBounds();
}