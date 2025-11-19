#include "player.h"

using namespace std;

Player::Player()
    :velocity{},activeProjectile{}, projectiles{}, health{}
{}

void Player::swap_projectile()
{
    return;
}

void Player::shoot() const
{
    return;
}

void Player::move(sf::Vector2f /*direction*/)
{
    return;
}

void Player::takeDamage(int /*amount*/)
{
    return;
}

void Player::handle(const sf::Event& /*event*/)
{
    return;
}

void Player::update(sf::Time /*dt*/)
{
    return;
}

void Player::render(sf::RenderWindow& /*window*/)
{
    return;
}

