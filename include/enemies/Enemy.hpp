#pragma once

#include "SFML/Graphics.hpp"

class Enemy{
public:
    Enemy(sf::Vector2f position);
    virtual ~Enemy();
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window);
    virtual void move(float x, float y);
    sf::FloatRect getSize();
    sf::Vector2f getPosition();
    sf::FloatRect getBounds();
    
protected:
    sf::Texture texture;
    sf::Sprite sprite;
private:

};