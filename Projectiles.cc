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

sf::Vector2f Projectiles:: projectile_calculate()
{
    //Ta in angle, för vinkeln och x_arrow för kraften
    // Vinkeln kan vi räkna ut genom att ta 360 - angle
    // X-arrow är ett flytall mellan 0 och 1?

     float real_angle = 360 - degree;
    
 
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

int main()
{
 



    sf::Texture texture;
    sf::Texture kofot_texture;
    if (!texture.loadFromFile("arrow.jpg"))
    {
	std::cout << "Fel:" << std::endl;
    }

     if (!kofot_texture.loadFromFile("kofot.png"))
    {
	std::cout << "Fel:" << std::endl;
    }



    
    sf::Sprite sight;
    sight.setTexture(texture);
    sight.setScale(0.1,0.1);
    sight.setPosition(0,560);

    sf::Sprite kofot;
    kofot.setTexture(kofot_texture);
    kofot.setScale(0.05,0.05);
    kofot.setPosition(20,540);
	


    
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");
    float degree{360};
    float speed{0.01};
    bool oscillate{false};
    bool width{false};
    float power{0.1};
    int state{0};
    
    while ( window.isOpen() )
    {

	if ( state == 0 )
	{
	    if ( degree < 280 )
	    {
		oscillate = true;
	    }

	    if ( degree > 360)
	    {
		oscillate = false;
	    }
	
	    if ( oscillate == true )
	    {

		degree += speed;
	    }

	    if ( oscillate == false)
	    {
		degree -= speed;
	    }


	}
	if ( state == 1 )

	{
	    if ( power < 0.05 )
	    {
		width = true;
	    }

	    if ( power > 0.5)
	    {
		width = false;
	    }
	
	    if ( width == true )
	    {

		power += 0.0001;
	    }

	    if ( width == false)
	    {
		power -= 0.0001;
	    }
	}

	
	
	  sight.setRotation(degree);
	  sight.setScale(power, 0.1);
	
	sf::Event event;
        while ( window.pollEvent(event) )
        {
            if (event.type == sf::Event::Closed )
	    {
                window.close();
	    }

	    if ( event.type == sf::Event::KeyPressed )
	    {

		if ( event.key.code == sf::Keyboard::Space)
		{
		   state += 1;
		}

		/*
		if (event.key.code ==  sf::Keyboard::Enter)
		{  
		    state = 2;
		}
		*/
	    }
	}
 
	window.clear(sf::Color::White);
	window.draw(sight);
	window.draw(kofot);
	window.display();
	
    }
}
  
