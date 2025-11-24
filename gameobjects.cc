#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

GameObjects::GameObjects() 
{};


/*
bool Gameobjects::collides() 
{
    return false;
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

/*
Gameobjects::~Gameobjects() 
{

}
*/
