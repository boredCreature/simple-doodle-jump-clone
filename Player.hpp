#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>

class Player {
public:
    Player(float x, float y);

    void handle_input();
    void update(float dt);
    void render(sf::RenderWindow& window);
    void jump();
    void springJump();
    void wrap();
    void reset(float x, float y);
    void addScore(float amount);
    sf::FloatRect getBounds();
    float getVelY();
    sf::Vector2f getPrivousPos();
    void setPosition(float x, float y);
    sf::Vector2f getPosition();
    int getScore() {return score; }
private:
    // sf::RectangleShape rect;

    sf::Image image;
    sf::Texture playerTexture;
    sf::Sprite playerSprite;
    sf::Vector2f velocity;
    sf::Vector2f previousPos;
    float speed;
    float gravity;

    float score;
    
};

#endif