#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <SFML/Graphics.hpp>
#include "entities/Spring.hpp"

class Player;

class Platform {
public:
    Platform(float x, float y);
    virtual ~Platform();
    virtual void update(float dt) = 0;
    void render(sf::RenderWindow& window);
    void move(float x, float y);
    virtual void onLandPlayer(Player& player);
    virtual void reset();
    void setOnSpring();
    void handleSpringCollision(Player& player);
    sf::FloatRect getBounds();
    sf::Vector2f getPosition();
    float getWidth();
    void setPosition(float x, float y);

protected:
    sf::Texture texture;
    sf::Sprite sprite;
    Spring* spring = nullptr;
private:

};


#endif