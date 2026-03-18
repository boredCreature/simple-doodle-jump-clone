#include "BreakablePlatfroms.hpp"
#include "CollisionSystem.hpp"
#include "constatns.hpp"
#include "Player.hpp"

BreakablePlatform::BreakablePlatform(float x, float y)
    : Platform(x, y)
{
    setColor(sf::Color::Red);   
    fallSpeed = 0.f;
    isBroke = false;
}

void BreakablePlatform::onLandPlayer(Player& player) {
    isBroke = true;
    fallSpeed = 200.f;
    player.jump();
}

void BreakablePlatform::update(float dt) {
    if (isBroke) {
        move(0, fallSpeed * dt);
    }
}

void BreakablePlatform::reset() {
    isBroke = false;
}
