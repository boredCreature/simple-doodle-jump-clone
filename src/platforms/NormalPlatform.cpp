#include "platforms/NormalPlatform.hpp"
#include "entities/Player.hpp"
#include "config/Constatns.hpp"

NormalPlatform::NormalPlatform(float x, float y)
    : Platform(x, y)
{
    texture.loadFromFile("assets/normal_platform.png");
    sprite.setTexture(texture);
    float scaleX = Constants::PLATFORM_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::PLATFORM_HEIGHT / sprite.getLocalBounds().height;
    sprite.setScale(scaleX, scaleY);
}

NormalPlatform::~NormalPlatform() {
    if (spring != nullptr) {
        delete spring;
    }
}

void NormalPlatform::update(float dt) {

}

