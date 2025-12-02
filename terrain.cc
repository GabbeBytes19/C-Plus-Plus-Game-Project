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

sf::FloatRect Terrain::bounds() const
{
    return shape.getGlobalBounds();
}

sf::Vector2f Terrain::get_position() const
{
    return shape.getPosition();
}


void Terrain::set_position(const sf::Vector2f& /*new_pos*/)
{
    return ;
}


ActiveWall::ActiveWall(const sf::Vector2f& size, const sf::Vector2f& position)
    : Terrain(size, position)
{
    // Tydlig väggfärg                                                          
    shape.setFillColor(sf::Color(80, 80, 80));      // mörkgrå                  
    shape.setOutlineColor(sf::Color::Black);
}


Floor::Floor(const sf::Vector2f& size, const sf::Vector2f& position)
    : Terrain(size, position)
{
    // Anpassa utseendet så golvet blir tydligt                                 
    shape.setFillColor(sf::Color(100, 200, 100));
    shape.setOutlineColor(sf::Color::Black);
} 


PassiveWall::PassiveWall(const sf::Vector2f& size, const sf::Vector2f& position)
    : Terrain(size, position)
{
    // Färg spelar egentligen ingen roll; den ritas ändå inte                   
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineThickness(0.f);
    
}

void PassiveWall::render(sf::RenderWindow& /*window*/)
{
    // Gör ingenting, väggen är osynlig
}
