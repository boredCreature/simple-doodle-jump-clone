#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <SFML/Graphics.hpp>

class Player;
class Spring;

class Platform {
public:
    Platform(float x, float y);
    virtual ~Platform();
    virtual void update(float dt);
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
    void setColor(sf::Color color);

private:
    sf::RectangleShape rect;
    Spring* spring = nullptr;

};


#endif