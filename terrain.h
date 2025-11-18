#ifndef TERRAIN_H
#define TERRAIN_H
#include "gameobjects.h"

class Terrain : public Gameobjects 
{
    public:
        Terrain();

        bool handle(const sf::Event& event) override;
        void update(const sf::Time& delta) override;
        void render(sf::RenderWindow& window) override;
};

#endif