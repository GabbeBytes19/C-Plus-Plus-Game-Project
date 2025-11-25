#ifndef TERRAIN_H
#define TERRAIN_H
#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class Terrain : public GameObjects
{
public:
    Terrain(const sf::Vector2f& size, const sf::Vector2f& position);

    void handle(const sf::Event& event) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
    sf::FloatRect bounds() const override; 
    sf::Vector2f get_position() const override;
    void set_position(const sf::Vector2f& new_pos) override;

private: 
    sf::RectangleShape shape;
};

#endif
