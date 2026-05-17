#ifndef BLUE_MONSTER_HPP
#define BLUE_MONSTER_HPP

#include "SFML/Graphics.hpp"
#include "enemies/Enemy.hpp"

class BlueMonster : public Enemy {
public:
    BlueMonster(float x, float y);
    virtual void update(float dt);
private:
    sf::Vector2f velocity;
    float speed;
};

#endif