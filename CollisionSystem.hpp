#include "Platform.hpp"
#include "Player.hpp"
#include <vector>

class CollisionSystem {
public:
    static void resolvePlayerPlatforms(
        Player& player,
        std::vector<Platform>& platforms);
};
