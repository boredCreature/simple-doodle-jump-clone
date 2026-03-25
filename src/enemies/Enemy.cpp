#include "enemies/Enemy.hpp"


Enemy::Enemy(sf::Texture& texture, sf::Vector2f postion) {
    sprite.setTexture(texture);
    sprite.setPosition(postion);
}

