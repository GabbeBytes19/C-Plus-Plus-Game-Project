#include "Projectiles.h"
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window.hpp>
#include <iostream>


/////////////////////////Projectiles-Klassen//////////////////////////////////
Projectiles::Projectiles(float deg, float pow, int ammo, float dmg, float r)
    :degree(deg),power(pow),ammunution(ammo),damage(dmg),radius(r)
{}

float Projectiles::area_damage()
{

    return 10.0f;
}

bool Projectiles::empty_ammo()
{
    return true;
}
void Projectiles::shoot()
{




    
}

sf::Vector2f projectile_calculate()
{


    return sf::Vector2f(1,2);
}


//////////////////////////////Bomb-Klassen/////////////////////

Bomb::Bomb(float deg, float pow)
    :Projectiles(deg,pow,5,50,30)
{}

bool Bomb::bounce()
{

    return true;
}

//////////////////////////////Missile-Klassen/////////////////////

Missile::Missile(float deg, float pow)
    :Projectiles(deg,pow,5,30,20)
{}

//////////////////////////////Split-Klassen/////////////////////

Split::Split(float deg, float pow)
    :Projectiles(deg,pow,5,20,15)
{}

bool Split::have_splitted()
{

    return true;
}

sf::Vector2f Split::get_split_position()
{


    return sf::Vector2f(1,2);
}

void Split::split_fire()
{

}

//////////////////////////////Default_Weapon-Klassen/////////////////////

Defualt_Weapon::Defualt_Weapon(float deg, float pow)
    :Projectiles(deg,pow,10000000,10,15)
{}





int main()
{
 /*
    sf::Texture texture;
    if (!texture.loadFromFile("black_sight.png"))
    {
	std::cout << "Fel:" << std::endl;
    }
    sf::Sprite sight;
    sight.setTexture(texture);
    sight.setScale(1000,1000);
    
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");
    while ( window.isOpen() )
    {
	sf::Event event;
        while ( window.pollEvent(event) )
        {
            if (event.type == sf::Event::Closed )
	    {
                window.close();
	    }
        }
 
	window.clear(sf::Color::White);
	window.draw(sight);
	window.display();
	
    }
 */
  

    return 0;
}
