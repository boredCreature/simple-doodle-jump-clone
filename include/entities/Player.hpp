#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>
#include "entities/Entity.hpp"

class Player : public Entity{
public:
    Player(float x, float y);
    void handle_input();
    virtual void update(float dt);
    void jump();
    void springJump();
    void onEnemyJump();
    void fall();
    void wrap();
    void initPlayer();
    void addScore(float amount);
    float getVelY();
    sf::Vector2f getPrivousPos();
    int getScore() {return score; }
    void fallAfterEnemy();
    bool isFallingAfterEnemy();
private:
    sf::Vector2f velocity;
    sf::Vector2f previousPos;
    float speed;
    float gravity;
    float score = 0;
    bool isFallingAfterEnemyCollision;
    sf::Texture leftDoodleTexture;
    
};

#endif