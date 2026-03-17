#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <SFML/Graphics.hpp>


class Platform {
public:
    Platform(float x, float y);
    virtual void update(float dt);
    void render(sf::RenderWindow& window);
    void move(float x, float y);
    sf::FloatRect getBounds();
    sf::Vector2f getPosition();
    float getWidth();
    void setPosition(float x, float y);
    sf::Vector2f getInitialPos() {return initalPos;}

private:
    sf::RectangleShape rect;

    sf::Vector2f initalPos;

};


#endif