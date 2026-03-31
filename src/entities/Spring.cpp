#include "entities/Spring.hpp"
#include "entities/Player.hpp"
#include "config/Constatns.hpp"
#include <iostream>

Spring::Spring(float x, float y) :
    Entity(x, y)
{
    texture.loadFromFile("assets/spring.png");
    sprite.setTexture(texture);
    float scaleX = Constants::SPRING_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::SPRING_HEIGHT / sprite.getLocalBounds().height;
    sprite.setScale(scaleX, scaleY);
    sprite.setOrigin(
        getLocalBounds().left + getLocalBounds().width / 2.f,
        getLocalBounds().top + getLocalBounds().height / 2.f
    );
}

void Spring::update(float dt) {

}

void Spring::handleCollision(Player& player) {
    bool isColliding = getGlobalBounds().intersects(player.getGlobalBounds());

    float playerPrevBottom = player.getPrivousPos().y + Constants::PLATFORM_HEIGHT;
    float springTop = getGlobalBounds().top;

    if (player.getVelY() > 0 and playerPrevBottom < springTop) {
        if (isColliding && !wasColliding) {
            player.springJump();
        }
        wasColliding = isColliding;
    }
}

void Spring::move(float x, float y) {
    sprite.move(x, y);
}

void Spring::reset() {
    wasColliding = false;
}

