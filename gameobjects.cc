#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

GameObjects::GameObjects() 
{};

/*
Gameobjects::~Gameobjects() 
{

}
*/

void GameObjects::handle(const sf::Event& /*event*/) //tog bort const
{
    return ;
}

void GameObjects::update(sf::Time /*dt*/) 
{
    return;
}

void GameObjects::render(sf::RenderWindow& /*window*/) 
{
    return;
}

bool GameObjects::collides(GameObjects* const other) const
{
    return bounds().intersects(other->bounds());
}

void GameObjects::set_turn(bool /*state*/)
{
    return;
}
