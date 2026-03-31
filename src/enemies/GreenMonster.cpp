#include "enemies/GreenMonster.hpp"
#include "config/Constatns.hpp"
#include "utils/Utils.hpp"
#include "platforms/NormalPlatform.hpp"
#include <iostream>

GreenMonster::GreenMonster(float x, float y)
    : Enemy(sf::Vector2f(x, y))
{   
    image.loadFromFile("assets/green_monster.png");
    image.createMaskFromColor(sf::Color::White);
    texture.loadFromImage(image);
    sprite.setTexture(texture);
    Utils::scaleSprite(sprite, 
                       Constants::GREEN_MONSTER_WIDTH, Constants::GREEN_MONSTER_HEIGHT);
    verticalSpeed = 25.f;
    movementLimit = 20.f;
    movementAmount = 0;

    // creating green monster platforms
    leftPlatform = new NormalPlatform(x, y + Constants::GREEN_MONSTER_HEIGHT + movementLimit);
    rightPlatform = new NormalPlatform(x + Constants::PLATFORM_WIDTH, y + Constants::GREEN_MONSTER_HEIGHT + movementLimit);
}

GreenMonster::~GreenMonster() {
    delete leftPlatform;
    delete rightPlatform;
}

void GreenMonster::update(float dt) {
    sprite.move(0, verticalSpeed * dt);
    movementAmount += verticalSpeed * dt;
    if (abs(movementAmount) >= movementLimit)
        verticalSpeed = -verticalSpeed;
}

void GreenMonster::render(sf::RenderWindow& window) {
    window.draw(sprite);
    leftPlatform->render(window);
    rightPlatform->render(window);
}

void GreenMonster::move(float x, float y) {
    sprite.move(x, y);
    leftPlatform->move(x, y);
    rightPlatform->move(x, y);
}



Platform* GreenMonster::getLeftPlatform() {
    return leftPlatform;
}

Platform* GreenMonster::getRightPlatform() {
    return rightPlatform;
}

