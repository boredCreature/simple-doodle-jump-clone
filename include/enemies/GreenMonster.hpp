#include "enemies/Enemy.hpp"

#include "SFML/Graphics.hpp"


class GreenMonster : public Enemy {
public:
    GreenMonster(sf::Texture& texutre, sf::Vector2f position);
    virtual void update(float dt) override;
    virtual void render(sf::RenderWindow& window);
private:
    float verticalSpeed;
    float movementLimit;

};