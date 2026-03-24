#include <iostream>
#include "Game.hpp"
#include "constatns.hpp"
#include "Utils.hpp"
#include "MovingPlatform.hpp"
#include "BreakablePlatfroms.hpp"
using namespace std;

Game::Game() :
    window(sf::VideoMode(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT), "doodle jump"),
    player(Constants::PLAYER_INITIAL_POS.x, Constants::PLAYER_INITIAL_POS.y)
{   
    backgroundTexture.loadFromFile("assets/background.png");
    background.setTexture(backgroundTexture);
    genPlatforms();
    textsInit();
    gameOver = false;

}

Game::~Game() {
    for (Platform* plat : platforms) {
        delete plat;
    }
}


void Game::textsInit() {

    font.loadFromFile("fonts/ariblk.ttf");

    gameOverText.setFont(font);
    gameOverText.setCharacterSize(30);
    gameOverText.setFillColor(sf::Color::Red);

    gameOverScoreText.setFont(font);
    gameOverScoreText.setCharacterSize(30);
    gameOverScoreText.setFillColor(sf::Color::Red);


    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::Red);
    scoreText.setPosition(10, 10);
}

void Game::genPlatforms() {
    for (int i = 0; i < 6; i++) {
        float x = 50 + i * 60;
        float y = 550 - i * 100;

        platforms.push_back(new Platform(x, y));
    }

    platforms.push_back(new MovingPlatform(50, 300));
    platforms.push_back(new MovingPlatform(150, 100));
    
    platforms.push_back(new BreakablePlatform(300, 150));


    Platform* platform = new Platform(10, 200);
    platform->setOnSpring();
    platforms.push_back(platform);
}

void Game::restart() {
    player.reset(Constants::PLAYER_INITIAL_POS.x, Constants::PLAYER_INITIAL_POS.y);
    for (Platform* plat : platforms) {
        delete plat;
    }
    platforms.clear();
    genPlatforms();
    gameOver = false;
}


void Game::run() {
    while (window.isOpen()) {

        processEvents();
        float dt = clock.restart().asSeconds();
        if (!gameOver) {
            update(dt);
            handle_scroll();
            CollisionSystem::resolvePlayerSpring(player, platforms);
            CollisionSystem::resolvePlayerPlatforms(player, platforms);
        }
        else {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
                restart();
            }
        }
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
    for (Platform* plat : platforms) {
        plat->update(dt);
    }
    checkGameOver();
    
}

void Game::render() {
    window.clear();
    window.draw(background);

    for (auto* platform : platforms) {
        platform->render(window);
    }
    player.render(window);
    UIRender();
    if (gameOver) 
        renderGameOver();
    window.display();
}

void Game::UIRender() {
    scoreText.setString(to_string(player.getScore()));
    window.draw(scoreText);

}


void Game::handle_scroll() {
    if (player.getPosition().y < Constants::SCREEN_MIDDLE) {
        float height_diff = Constants::SCREEN_MIDDLE - player.getPosition().y;
        player.addScore(height_diff);
        for (auto* plat : platforms) {

            if (height_diff > 0)
                plat->move(0, height_diff);

            if (plat->getPosition().y > Constants::WINDOW_HEIGHT) 
                regenPlatform(plat, platforms);
        }
        player.setPosition(player.getPosition().x, Constants::SCREEN_MIDDLE);
    }
}

void Game::regenPlatform(Platform* plat, std::vector<Platform*>& platforms) {

    sf::Vector2f highestPlatPos = findTheHighestPlatPos(platforms);

    float gap = Constants::MIN_PLATFORM_GAP + rand() % (int)(0.7 * Constants::MAX_PLATFORM_GAP);
    float new_y = highestPlatPos.y - gap;

    float offset = (rand() % (int)(2 * Constants::MAX_HORIZENTAL_MOVE)) 
                   - Constants::MAX_HORIZENTAL_MOVE;

    float new_x = highestPlatPos.x + offset;

    float maxX = Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH;

    if (new_x < 0) new_x = 0;
    if (new_x > maxX) new_x = maxX;

    plat->reset();
    plat->setPosition(new_x, new_y);
}


sf::Vector2f Game::findTheHighestPlatPos(vector<Platform*>& platforms) {
    sf::Vector2f highestPos(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT);
    for (auto* plat : platforms) {
        float platY = plat->getPosition().y;
        if (platY < highestPos.y) {
            highestPos = plat->getPosition();
        }
    }
    return highestPos;
}

void Game::checkGameOver() {
    if (player.getPosition().y > Constants::WINDOW_HEIGHT)
        gameOver = true;
}

void Game::showText(sf::Text& text, string message, int charSize, sf::Vector2f pos) {
    text.setFont(font);
    text.setString(message);
    text.setCharacterSize(charSize);
    text.setFillColor(sf::Color::White);
    text.setPosition(pos);
    window.draw(text);
}

void Game::renderGameOver() {

    gameOverText.setString("GAME OVER!");
    centerTextOrigin(gameOverText);
    gameOverText.setPosition(Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f);


    gameOverScoreText.setString("SCORE: " + to_string(player.getScore()));
    centerTextOrigin(gameOverScoreText);
    gameOverScoreText.setPosition(300, 100);
    
    window.clear();
    window.draw(gameOverText);
    window.draw(gameOverScoreText);
}
