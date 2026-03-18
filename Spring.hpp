#pragma once

#include "SFML/Graphics.hpp"

class Player;


class Spring {
public:
    Spring(float x, float y);
    void render(sf::RenderWindow& window);
    void move(float x, float y);
    void handleCollision(Player& player);
    void reset();
    void setPosition(float x, float y);
    sf::FloatRect getLocalBounds();
    sf::FloatRect getBounds();
private:
    sf::RectangleShape rect;
    bool wasColliding = false;


};