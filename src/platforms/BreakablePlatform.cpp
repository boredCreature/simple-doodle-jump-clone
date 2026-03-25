#include "platforms/BreakablePlatfroms.hpp"
#include "systems/CollisionSystem.hpp"
#include "config/Constatns.hpp"
#include "entities/Player.hpp"

BreakablePlatform::BreakablePlatform(float x, float y)
    : Platform(x, y)
{
    texture.loadFromFile("assets/broken_platform.png");
    sprite.setTexture(texture, true);
    float scale = Constants::PLATFORM_WIDTH / sprite.getLocalBounds().width;
    sprite.setScale(scale, scale);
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
