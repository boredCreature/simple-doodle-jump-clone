#include "Player.hpp"
#include "constatns.hpp"

Player::Player(float x, float y) : velocity(0.f, 0.f)
{
    rect.setSize(sf::Vector2f(Constants::PLAYER_WIDTH, Constants::PLAYER_HEIGHT));
    rect.setFillColor(sf::Color::Green);
    rect.setPosition(x, y);
    speed = 200.f;
    gravity = 500.f;
}


void Player::handle_input() {

    velocity.x = 0;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        velocity.x = speed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        velocity.x = -speed;                         // <- should subtract
}


void Player::update(float dt) {
    velocity.y += gravity * dt;
    previousPos = rect.getPosition();
    rect.move(velocity * dt);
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

