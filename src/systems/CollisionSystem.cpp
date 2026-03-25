#include "systems/CollisionSystem.hpp"

void CollisionSystem::resolvePlayerPlatforms(
    Player& player,
    std::vector<Platform*> platforms)
{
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
    std::vector<Platform*> platforms
)

{
    for (Platform* plat : platforms) {
        plat->handleSpringCollision(player);
    }
}


