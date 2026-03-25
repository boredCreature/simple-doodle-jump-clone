#include "platforms/Platform.hpp"
class Player;

class BreakablePlatform : public Platform {
public:
    BreakablePlatform(float x, float y);

    virtual void update(float dt) override;
    virtual void onLandPlayer(Player& player) override;
    virtual void reset() override;
private:

    // states
    bool isBroke;
    
    sf::Texture brokenTexture;
    float fallSpeed;

};