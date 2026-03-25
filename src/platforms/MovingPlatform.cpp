#include "platforms/MovingPlatform.hpp"
#include "config/Constatns.hpp"


MovingPlatform::MovingPlatform(float x, float y)
    : Platform(x, y)
{
    texture.loadFromFile("assets/moving_platform.png");
    sprite.setTexture(texture, true);
    float scaleX = Constants::PLATFORM_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::PLATFORM_HEIGHT / sprite.getLocalBounds().height;
    sprite.setScale(scaleX, scaleX);
    speed = 80.f;
}

void MovingPlatform::update(float dt) {
    move(speed * dt, 0);

    if (getPosition().x < 0 ||
        getPosition().x > Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH)
    {
        speed = -speed;
    }
} 