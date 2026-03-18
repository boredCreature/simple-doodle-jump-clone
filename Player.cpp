#include "Player.hpp"
#include "constatns.hpp"

Player::Player(float x, float y)
{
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
    previousPos = rect.getPosition();
    rect.move(velocity * dt);
    wrap();
}


void Player::render(sf::RenderWindow& window) {
    window.draw(rect);
}

sf::FloatRect Player::getBounds() {
    return rect.getGlobalBounds();
}

void Player::jump() {
    velocity.y = -500.f;
}

void Player::springJump() {
    velocity.y = - 800.f;
}

void Player::wrap() {
    float length = rect.getSize().x;
    if (rect.getPosition().x + length < 0) {
        rect.setPosition(Constants::WINDOW_WIDTH, rect.getPosition().y);
    }

    if (rect.getPosition().x > Constants::WINDOW_WIDTH) {
        rect.setPosition(-length, rect.getPosition().y);
    }
}

void Player::reset(float x, float y) {
    rect.setSize(sf::Vector2f(Constants::PLAYER_WIDTH, Constants::PLAYER_HEIGHT));
    rect.setFillColor(sf::Color::Green);
    rect.setPosition(x, y);
    velocity = sf::Vector2f(0.f, 0.f);
    speed = Constants::HORIZENTAL_SPEED;
    gravity = Constants::GRAVITY;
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
    rect.setPosition(sf::Vector2f(x, y));
}

sf::Vector2f Player::getPosition() {
    return rect.getPosition();
}


