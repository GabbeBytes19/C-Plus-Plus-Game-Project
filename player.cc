#include "player.h"

using namespace std;

Player::Player()
    :Gameobject{}, velocity{}, projectiles{}, health{}
{}

void swap_projectile()
{
}

void shoot() const
{
}

void move(sf::Vector2f direction)
{
}

void takeDamage(int amount)
{
}

bool handle(sf::Event event) override
{
    return true;
}

void update(sf::Time delta) override
{
}

void render(sf::RenderWindow& window) override
{
}
