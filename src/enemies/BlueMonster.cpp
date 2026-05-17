#include "enemies/BlueMonster.hpp"
#include "config/Constatns.hpp"
#include "utils/Utils.hpp"

BlueMonster::BlueMonster(float x, float y) 
    : Enemy(sf::Vector2f(x, y)) 
{
    texture.loadFromFile("assets/BlueMonster.png");
    sprite.setTexture(texture);

    // فریم اول: حرکت به راست
    sprite.setTextureRect(sf::IntRect(0, 0, 42, 53));

    Utils::scaleSprite(sprite, 
                       Constants::BLUE_MONSTER_WIDTH, Constants::BLUE_MONSTER_HEIGHT);
    

    speed = 80.f;
    velocity = sf::Vector2f(speed, 0.f);
}

void BlueMonster::update(float dt) {
    sprite.move(velocity * dt);

    float left = sprite.getPosition().x;
    float right = left + sprite.getGlobalBounds().width;

    if (right >= Constants::WINDOW_WIDTH) {
        sprite.setPosition(Constants::WINDOW_WIDTH - sprite.getGlobalBounds().width,
                           sprite.getPosition().y);

        velocity.x = -speed;

        // فریم حرکت به چپ
        sprite.setTextureRect(sf::IntRect(42, 0, 42, 53));
    }

    if (left <= 0.f) {
        sprite.setPosition(0.f, sprite.getPosition().y);

        velocity.x = speed;

        // فریم حرکت به راست
        sprite.setTextureRect(sf::IntRect(0, 0, 42, 53));
    }
}
