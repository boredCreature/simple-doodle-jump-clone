#include "Player.hpp"
#include "constatns.hpp"

Player::Player(float x, float y)
{
    image.loadFromFile("assets/player.png");
    image.createMaskFromColor(sf::Color::White);
    playerTexture.loadFromImage(image);
    playerSprite.setTexture(playerTexture);
    float scaleX = Constants::PLAYER_WIDTH / playerSprite.getLocalBounds().width;
    float scaleY = Constants::PLAYER_HEIGHT / playerSprite.getLocalBounds().height;
    playerSprite.scale(scaleX, scaleY);
    reset(x, y);
}

void Player::handle_input() {

    velocity.x = 0;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        velocity.x = speed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        velocity.x = -speed;                         
}


void Player::update(float dt) {
    velocity.y += gravity * dt;
    previousPos = playerSprite.getPosition();
    playerSprite.move(velocity * dt);
    wrap();
}


void Player::render(sf::RenderWindow& window) {
    window.draw(playerSprite);
}

sf::FloatRect Player::getBounds() {
    return playerSprite.getGlobalBounds();
}

void Player::jump() {
    velocity.y = -500.f;
}

void Player::springJump() {
    velocity.y = - 800.f;
}

void Player::wrap() {
    float length = playerTexture.getSize().x;
    if (playerSprite.getPosition().x + length < 0) {
        playerSprite.setPosition(Constants::WINDOW_WIDTH, playerSprite.getPosition().y);
    }

    if (playerSprite.getPosition().x > Constants::WINDOW_WIDTH) {
        playerSprite.setPosition(-length, playerSprite.getPosition().y);
    }
}

void Player::reset(float x, float y) {
    velocity = sf::Vector2f(0.f, 0.f);
    speed = Constants::HORIZENTAL_SPEED;
    gravity = Constants::GRAVITY;
    playerSprite.setPosition(x, y);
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

void Player::setPosition(float x, float y) {
    playerSprite.setPosition(sf::Vector2f(x, y));
}

sf::Vector2f Player::getPosition() {
    return playerSprite.getPosition();
}


