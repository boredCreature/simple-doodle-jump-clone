#include "entities/Spring.hpp"
#include "entities/Player.hpp"
#include "config/Constatns.hpp"
#include <iostream>


Spring::Spring(float x, float y) :
    Entity(x, y)
{
    texture.loadFromFile("assets/spring_sprite.png");
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(0, 0, 25, 16));
    float scaleX = Constants::SPRING_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::SPRING_HEIGHT / sprite.getLocalBounds().height;
    sprite.setScale(scaleX, scaleY);
    sprite.setOrigin(
        getLocalBounds().left + getLocalBounds().width / 2.f,
        getLocalBounds().top + getLocalBounds().height / 2.f
    );

}

void Spring::update(float dt) {
    if (activated) {
        timer += dt;
        if (timer >= 0.01f) {
            activated = false;
            sprite.setTextureRect(sf::IntRect(0, 0, 25, 16));
        }
    }
}

void Spring::handleCollision(Player& player) {
    bool isColliding = getGlobalBounds().intersects(player.getGlobalBounds());

    float playerPrevBottom = player.getPrivousPos().y + Constants::PLATFORM_HEIGHT;
    float springTop = getGlobalBounds().top;

   if (player.getVelY() > 0 && playerPrevBottom < springTop) {
    if (isColliding && !wasColliding && !activated) {
        player.springJump();
        activate();
    }
    wasColliding = isColliding;
}

}

void Spring::move(float x, float y) {
    sprite.move(x, y);
}

void Spring::reset() {
    wasColliding = false;
    activated = false;
    timer = 0.f;
    sprite.setTextureRect(sf::IntRect(0, 0, 25, 16));
}

void Spring::activate() {
    activated = true;
    timer = 0.f;
    sprite.setTextureRect(sf::IntRect(0, 20, 25, 16));
}

