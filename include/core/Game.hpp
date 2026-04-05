#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include "entities/Player.hpp"
#include "platforms/Platform.hpp"
#include "systems/CollisionSystem.hpp"
#include "enemies/Enemy.hpp"
#include "config/Constatns.hpp"
#include <vector>
#include <string>
#include <random>

struct Range
{
    float minX;
    float maxX;
};

class Game {
public:
    Game();
    ~Game();
    void run();
private:
    sf::RenderWindow window;
    sf::Clock clock;
    Player player;

    std::vector<Platform*> platforms;
    std::vector<Enemy*> enemies;

    void processEvents();
    void update(float dt);
    void render();

    Platform* createRandomPlatform(float x, float y);
    void genPlatforms();

    void handle_scroll();
    void scrollPlatforms(float heightDiff);
    void scrollEnemies(float hieghtDiff);
    void regenPlatform(Platform* plat, std::vector<Platform*>& platforms);
    sf::Vector2f findTheHighestPlatPos(std::vector<Platform*>& platforms);

    void checkGameOver();

    // game states
    bool gameOver;

    sf::Font font;
    sf::Text gameOverText;
    sf::Text gameOverScoreText;
    sf::Text scoreText;


    void handleGameOverText();
    void showText(sf::Text& text, std::string message, int charSize, sf::Vector2f pos);
    void renderGameOver();

    void restart();


    void UIRender();
    void textsInit();

    sf::Texture backgroundTexture;
    sf::Sprite background;

    float distanceTraveled = 0;

    // for enemies
    void trySpawnEnemy();
    void cleanUpEnemies();
    float nextEnemySpawnHeight;
    void removePlatform(Platform* p);
    std::mt19937 gen;
    bool isPlatformSafe(float x, float y);
};



#endif