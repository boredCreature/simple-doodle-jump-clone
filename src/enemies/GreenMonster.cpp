#include "enemies/GreenMonster.hpp"

GreenMonster::GreenMonster(sf::Texture& texture, sf::Vector2f position)
    : Enemy(texture, position)
{
    verticalSpeed = 10.f;
    movementLimit = 20.f;
}

void GreenMonster::update(float dt) {
    float movementUp = 0;
    sprite.move(0, -verticalSpeed * dt);
    movementUp += verticalSpeed * dt;
    if (movementUp >= movementLimit) {
        sprite.move(0, verticalSpeed * dt);
    }
}

void GreenMonster::render(sf::RenderWindow& window) {
    window.draw(sprite);
}