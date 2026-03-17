#include <iostream>
#include "Game.hpp"
#include "constatns.hpp"
using namespace std;

Game::Game() :
    window(sf::VideoMode(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT), "doodle jump"),
    player(300.f, 200.f)
{   
    for (int i = 0; i < 6; i++) {
        float x = 50 + i * 60;
        float y = 550 - i * 100;

        platforms.push_back(Platform(x, y));
    }
}

void Game::run() {
    while (window.isOpen()) {

        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        handle_scroll();
        CollisionSystem::resolvePlayerPlatforms(player, platforms);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
    }

    player.handle_input();
}

void Game::update(float dt) {
    player.update(dt);
}

void Game::render() {
    window.clear();
    for (auto platform : platforms) {
        platform.render(window);
    }
    player.render(window);
    window.display();
}

void Game::handle_scroll() {
    if (player.getPosition().y < Constants::SCREEN_MIDDLE) {
        float height_diff = Constants::SCREEN_MIDDLE - player.getPosition().y;
        for (auto& plat : platforms) {

            if (height_diff > 0)
                plat.move(0, height_diff);

            if (plat.getPosition().y > Constants::WINDOW_HEIGHT) 
                regenPlatform(plat, platforms);
        }
        player.setPosition(player.getPosition().x, Constants::SCREEN_MIDDLE);
    }
}

void Game::regenPlatform(Platform& plat, std::vector<Platform>& platforms) {

    sf::Vector2f highestPlatPos = findTheHighestPlatPos(platforms);

    float gap = Constants::MIN_PLATFORM_GAP + rand() % (int)(0.7 * Constants::MAX_PLATFORM_GAP);
    float new_y = highestPlatPos.y - gap;

    float offset = (rand() % (int)(2 * Constants::MAX_HORIZENTAL_MOVE)) 
                   - Constants::MAX_HORIZENTAL_MOVE;

    float new_x = highestPlatPos.x + offset;

    float maxX = Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH;

    if (new_x < 0) new_x = 0;
    if (new_x > maxX) new_x = maxX;

    plat.setPosition(new_x, new_y);
}


sf::Vector2f Game::findTheHighestPlatPos(vector<Platform>& platforms) {
    sf::Vector2f highestPos(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT);
    for (auto& plat : platforms) {
        float platY = plat.getPosition().y;
        if (platY < highestPos.y) {
            highestPos = plat.getPosition();
        }
    }
    return highestPos;
}

