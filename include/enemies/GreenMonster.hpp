#pragma once

#include "enemies/Enemy.hpp"

#include "SFML/Graphics.hpp"

class Platform;

class GreenMonster : public Enemy {
public:
    GreenMonster(float x, float y);
    virtual ~GreenMonster();
    virtual void update(float dt) override;
    virtual void render(sf::RenderWindow& window);
    void setPlatformsUnder(float initPosX, float initPosY);
    virtual void move(float x, float y);

    Platform* getLeftPlatform();
    Platform* getRightPlatform();
private:
    sf::Image image;
    float verticalSpeed;
    float movementAmount;
    float movementLimit;

    Platform* leftPlatform;
    Platform* rightPlatform;
};