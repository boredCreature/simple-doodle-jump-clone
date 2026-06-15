#include "systems/CollisionSystem.hpp"

void CollisionSystem::resolvePlayerPlatforms(
    Player& player,
    std::vector<Platform*>& platforms)
{
    
    if (player.isFallingAfterEnemy()) 
        return;
    
    
    sf::FloatRect playerBounds = player.getGlobalBounds();

    for (auto* platform : platforms) {
        sf::FloatRect platBounds = platform->getBounds();

        if (playerBounds.intersects(platBounds)) {
            float prevPlayerBottom = player.getPrivousPos().y + player.getGlobalBounds().height;
            float platTop = platBounds.top;

            if (player.getVelY() > 0 && prevPlayerBottom <= platTop) {
                player.setPosition(playerBounds.left, platTop - playerBounds.height);
                platform->onLandPlayer(player);
            }
        }
    }   
}

void CollisionSystem::resolvePlayerSpring(
    Player& player,
    std::vector<Platform*>& platforms
)

{
    if (player.isFallingAfterEnemy())
        return;
    for (Platform* plat : platforms) {
        plat->handleSpringCollision(player);
    }
}

void CollisionSystem::resolvePlayerEnemy(
    Player& player,
    std::vector<Enemy*>& enemies
)
{
    sf::FloatRect playerBounds = player.getGlobalBounds();

    for (int i = enemies.size() - 1; i >= 0; i--) {

        Enemy* enemy = enemies[i];
        sf::FloatRect enemyBounds = enemy->getBounds();

        if (!playerBounds.intersects(enemyBounds))
            continue;

        float playerPrevBottom = player.getPrivousPos().y + playerBounds.height;
        float enemyTop = enemyBounds.top;

        if (player.getVelY() > 0 && playerPrevBottom <= enemyTop) {
            player.onEnemyJump();
        }
        else {
            player.fallAfterEnemy();
        }
    }
}
