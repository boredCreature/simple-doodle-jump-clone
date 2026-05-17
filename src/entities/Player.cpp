#include "entities/Player.hpp"
#include "config/Constatns.hpp"

Player::Player(float x, float y) :
    Entity(x, y)
{
    texture.loadFromFile("assets/right_doodle.png");
    leftDoodleTexture.loadFromFile("assets/left_doodle.png");
    sprite.setTexture(texture);
    float scaleX = Constants::PLAYER_WIDTH / sprite.getLocalBounds().width;
    float scaleY = Constants::PLAYER_HEIGHT / sprite.getLocalBounds().height;
    sprite.scale(scaleX, scaleY);
    initPlayer();
}

void Player::handle_input() {

    if (isFallingAfterEnemyCollision) {
        return;
    }

    velocity.x = 0;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        velocity.x = speed;
        sprite.setTexture(texture);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        velocity.x = -speed;
        sprite.setTexture(leftDoodleTexture); 
    }                        
}


void Player::update(float dt) {
    velocity.y += gravity * dt;
    previousPos = sprite.getPosition();
    sprite.move(velocity * dt);
    wrap();
}

void Player::jump() {
    velocity.y = -500.f;
}

void Player::springJump() {
    velocity.y = - 800.f;
}

void Player::onEnemyJump() {
    velocity.y = - 800.f;
}

void Player::fall() {
    velocity.y = 300.f;
}


void Player::wrap() {
    float length = texture.getSize().x;
    if (sprite.getPosition().x + length < 0) {
        sprite.setPosition(Constants::WINDOW_WIDTH, sprite.getPosition().y);
    }

    if (sprite.getPosition().x > Constants::WINDOW_WIDTH) {
        sprite.setPosition(-length, sprite.getPosition().y);
    }
}

void Player::initPlayer() {
    velocity = sf::Vector2f(0.f, 0.f);
    speed = Constants::HORIZENTAL_SPEED;
    gravity = Constants::GRAVITY;
    score = 0;
    isFallingAfterEnemyCollision = false;
    sprite.setPosition(Constants::PLAYER_INITIAL_POS);
}

void Player::addScore(float amount) {
    score += amount;
}

float Player::getVelY() {
    return velocity.y;
}

sf::Vector2f Player::getPrivousPos() {
    return previousPos;
}

void Player::fallAfterEnemy() {
    isFallingAfterEnemyCollision = true;
    fall();
}

bool Player::isFallingAfterEnemy() {
    return isFallingAfterEnemyCollision;
}
