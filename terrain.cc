#include "terrain.h"

Terrain::Terrain(const sf::Vector2f& size, const sf::Vector2f& position) 
    :GameObjects{}, shape{}
{
    shape.setSize(size);
    shape.setPosition(position);

    shape.setFillColor(sf::Color(100, 200, 100)); 

    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::Black); 

}

void Terrain::handle(const sf::Event& /*event*/) 
{

}

void Terrain::update(sf::Time /*dt*/) 
{

}

void Terrain::render(sf::RenderWindow& window) 
{
    window.draw(shape);
}

sf::FloatRect Terrain::getBounds() const
{
    return shape.getGlobalBounds();
}

