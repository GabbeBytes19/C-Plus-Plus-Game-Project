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



///////7
//tog bort main
/*
int main()
{
 
    sf::Texture texture;
    if (!texture.loadFromFile("arrow.jpg"))
    {
	std::cout << "Fel:" << std::endl;
    }
    sf::Sprite sight;
    sight.setTexture(texture);
    sight.setScale(0.1,0.1);
    sight.setPosition(0,560);


    
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");
    float angle{359};
    float speed{0.01};
    bool oscillate{false};
    bool width{false};
    bool blank_space{false};
    bool blank_space_second_time{false};
    float x_arrow{0.1};
    float y_arrow{0.1};
    
    
    while ( window.isOpen() )
    {

	if ( blank_space == false )
	{
	    if ( angle < 280 )
	    {
		oscillate = true;
	    }

	    if ( angle > 359)
	    {
		oscillate = false;
	    }
	
	    if ( oscillate == true )
	    {

		angle += speed;
	    }

	    if ( oscillate == false)
	    {
		angle -= speed;
	    }


	}
	if ( blank_space == true and blank_space_second_time == false )

	{
	    if ( x_arrow < 0.05 )
	    {
		width = true;
	    }

	    if ( x_arrow > 0.5)
	    {
		width = false;
	    }
	
	    if ( width == true )
	    {

		x_arrow += 0.005;
	    }

	    if ( width == false)
	    {
		x_arrow -= 0.005;
	    }
	}

	
	
	  sight.setRotation(angle);
	  sight.setScale(x_arrow, 0.1);
	
	sf::Event event;
        while ( window.pollEvent(event) )
        {
            if (event.type == sf::Event::Closed )
	    {
                window.close();
	    }

	    if ( event.type == sf::Event::KeyPressed )
	    {

		if ( sf::Keyboard::Space)
		{
		   blank_space = true;
		}

		
		if ( sf::Keyboard::Space and blank_space == true)
		{  
		   blank_space_second_time = true;
		}



		


	      
        }
 
	window.clear(sf::Color::White);
	window.draw(sight);
	window.display();
	
    }

*/
 
  
