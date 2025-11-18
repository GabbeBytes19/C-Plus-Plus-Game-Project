#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include "gameobjects.h"

class Player : public Gameobjects
{
public:
    Player();
    void swap_projectile();
    void shoot() const;
    void move(sf::Vector2f direction);
    void takeDamage(int amount);
    bool handle(sf::Event event) override;
    void update(sf::Time delta) override;
    void render(sf::RenderWindow& window) override;
private:
    float velocity;
    int activeProjectile;
    std::vector<Gameobjects*> projectiles;
    int health;
};

#endif
