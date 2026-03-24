#include "SFML/Graphics.hpp"

class Enemy{
public:
    Enemy(sf::Texture& texture, sf::Vector2f position);
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
protected:
    sf::Texture texture;
    sf::Sprite sprite;
private:

};