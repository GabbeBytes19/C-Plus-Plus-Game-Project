#ifndef TERRAIN_H
#define TERRAIN_H
#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class Terrain : public GameObjects 
{
    public:
        Terrain();
        void handle(const sf::Event& event) override;
        void update(sf::Time dt) override;
        void render(sf::RenderWindow& window) override;
};

#endif