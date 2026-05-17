#include <iostream>
#include <random>
#include "core/Game.hpp"
#include "config/Constatns.hpp"
#include "utils/Utils.hpp"
#include "platforms/MovingPlatform.hpp"
#include "platforms/BreakablePlatfroms.hpp"
#include "platforms/NormalPlatform.hpp"
#include "enemies/Enemy.hpp"
#include "enemies/GreenMonster.hpp"
#include "enemies/BlueMonster.hpp"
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
    nextEnemySpawnHeight = 3500.f;
    gen.seed(std::random_device{}());

}

Game::~Game() {
    for (Platform* plat : platforms) {
        delete plat;
    }

    for (Enemy* enemy : enemies) {
        delete enemy;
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
    std::random_device rd;
    

    std::uniform_real_distribution<> distHeight(Constants::MIN_PLATFORM_GAP, Constants::MAX_PLATFORM_GAP);
    std::uniform_real_distribution<> springChance(0, 1);
    std::uniform_real_distribution<> distType(0, 1);

    float playerX = player.getPosition().x;
    float playerY = player.getPosition().y;

    float startPlatformY = playerY + 30.f;

    Platform* firstPlat = new NormalPlatform(playerX, startPlatformY);
    platforms.push_back(firstPlat);

    float lastX = playerX;
    float lastY = startPlatformY;

    for (int i = 0; i < Constants::INITIAL_PLATFORM_COUNT; i ++) {
        float deltaY = distHeight(gen);
   
        float newY = lastY - deltaY;
        float newX = rand() % (int)(Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH);

        if (newX < 0)
            newX = 0;
        if (newX > Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH)
            newX = Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH;

        double prob = distType(gen);
        Platform* p = nullptr;

        if (prob < 0.7) {
            p = new NormalPlatform(newX, newY);

            if (springChance(gen) < 0.3)
                p->setOnSpring();
        }

        else if (prob < 0.85) {
            p = new MovingPlatform(newX, newY);
        }

        else {
            p = new BreakablePlatform(newX, newY);
        }
        
        platforms.push_back(p);
        
        lastX = newX;
        lastY = newY;
    }

}

void Game::trySpawnEnemy() {

    if (distanceTraveled < nextEnemySpawnHeight)
        return;

    std::uniform_real_distribution<float> xDist(
        0.f,
        Constants::WINDOW_WIDTH - Constants::GREEN_MONSTER_WIDTH
    );

    float x, y;
    y = -300.f;

    bool safe = false;

    // Try multiple times to find a safe spawn
    for (int attempts = 0; attempts < 15; attempts++) {

        x = xDist(gen);

        safe = true;

        sf::FloatRect enemyBox(
            x,
            y,
            Constants::GREEN_MONSTER_WIDTH,
            Constants::GREEN_MONSTER_HEIGHT
        );

        for (Platform* p : platforms) {

            sf::FloatRect plat = p->getBounds();

            const float marginX = 150.f;
            const float marginY = 80.f;

            float pLeft   = plat.left   - marginX;
            float pRight  = plat.left + plat.width  + marginX;
            float pTop    = plat.top    - marginY;
            float pBottom = plat.top + plat.height + marginY;

            bool overlapX = (enemyBox.left < pRight) &&
                            (enemyBox.left + enemyBox.width > pLeft);

            bool overlapY = (enemyBox.top < pBottom) &&
                            (enemyBox.top + enemyBox.height > pTop);

            if (overlapX && overlapY) {
                safe = false;
                break;
            }
        }

        if (safe) break;
    }

    if (!safe) {
        return;
    }   

    std::uniform_real_distribution<float> enemyType(0.f, 1.f);

    Enemy* monster;

    if (enemyType(gen) < 0.5f)
    {
        monster = new GreenMonster(x, y);
    }
    else
    {
        monster = new BlueMonster(x, y);
    }

    enemies.push_back(monster);

    float gap = 1500 + rand() % 1500;
    nextEnemySpawnHeight += gap;
}


void Game::cleanUpEnemies() {
    for (int i = enemies.size() - 1; i >= 0; i --) {
        if (enemies[i]->getPosition().y > Constants::WINDOW_HEIGHT) {
            delete enemies[i];
            enemies.erase(enemies.begin() + i);
        }
    }
}

void Game::restart() {
    player.initPlayer();
    for (Platform* plat : platforms) {
        delete plat;
    }
    platforms.clear();
    for (Enemy* enemy : enemies) {
        delete enemy;
    }
    enemies.clear();
    genPlatforms();
    gameOver = false;
    distanceTraveled = 0;
    nextEnemySpawnHeight = 2000.f;
}


void Game::run() {
    while (window.isOpen()) {

        processEvents();
        float dt = clock.restart().asSeconds();
        if (!gameOver) {
            update(dt);
            handle_scroll();
            CollisionSystem::resolvePlayerEnemy(player, enemies);   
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
    for (Enemy* enemy : enemies) {
        enemy->update(dt);
    }
    trySpawnEnemy();
    cleanUpEnemies();
    checkGameOver();
}

void Game::render() {
    window.clear();
    window.draw(background);

    for (auto* platform : platforms) {
        platform->render(window);
    }

    for (auto* enemy : enemies) {
        enemy->render(window);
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
        float heightDiff = Constants::SCREEN_MIDDLE - player.getPosition().y;
        distanceTraveled += heightDiff;
        player.addScore(heightDiff);
        scrollPlatforms(heightDiff);
        scrollEnemies(heightDiff);
        player.setPosition(player.getPosition().x, Constants::SCREEN_MIDDLE);
    }
}

void Game::scrollPlatforms(float heightDiff) {
    for (auto* plat : platforms) {

        if (heightDiff > 0)
            plat->move(0, heightDiff);

        if (plat->getPosition().y > Constants::WINDOW_HEIGHT)
                regenPlatform(plat, platforms);;
    }    
}

void Game::scrollEnemies(float heightDiff) {
    for (auto* enemy : enemies) {
        if (heightDiff > 0) {
            enemy->move(0, heightDiff);
        }
    }
}

void Game::regenPlatform(Platform* plat, std::vector<Platform*>& platforms) {

    sf::Vector2f highestPlatPos = findTheHighestPlatPos(platforms);

    float new_x, new_y;

    while (true) {

    float gap = Constants::MIN_PLATFORM_GAP +
                rand() % (int)(0.7 * Constants::MAX_PLATFORM_GAP);

    new_y = highestPlatPos.y - gap;

    float offset =
        (rand() % (int)(2 * Constants::MAX_HORIZENTAL_MOVE))
        - Constants::MAX_HORIZENTAL_MOVE;

    new_x = highestPlatPos.x + offset;

    float maxX = Constants::WINDOW_WIDTH - Constants::PLATFORM_WIDTH;

    if (new_x < 0 || new_x > maxX)
        continue;

    if (isPlatformSafe(new_x, new_y))
        break;
}

    plat->reset();
    plat->setPosition(new_x, new_y);
}



bool Game::isPlatformSafe(float x, float y) {

    float platLeft   = x;
    float platRight  = x + Constants::PLATFORM_WIDTH;
    float platTop    = y;
    float platBottom = y + Constants::PLATFORM_HEIGHT;

    const float marginX = 180.f;     // extended avoidance zone
    const float marginY = 120.f;

    for (Enemy* enemy : enemies) {
        sf::FloatRect e = enemy->getBounds();

        float eLeft   = e.left   - marginX;
        float eRight  = e.left + e.width  + marginX;
        float eTop    = e.top    - marginY;
        float eBottom = e.top + e.height + marginY;

        bool overlapX = (platLeft < eRight) && (platRight > eLeft);
        bool overlapY = (platTop < eBottom) && (platBottom > eTop);

        if (overlapX && overlapY)
            return false;
    }
    return true;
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
    Utils::centerTextOrigin(gameOverText);
    gameOverText.setPosition(Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f);


    gameOverScoreText.setString("SCORE: " + to_string(player.getScore()));
    Utils::centerTextOrigin(gameOverScoreText);
    gameOverScoreText.setPosition(300, 100);
    
    window.clear();
    window.draw(gameOverText);
    window.draw(gameOverScoreText);
}


void Game::removePlatform(Platform* p) {
    for (int i = platforms.size() - 1; i >= 0; i--) {
        if (platforms[i] == p) {
            platforms.erase(platforms.begin() + i);
        }
    }
}