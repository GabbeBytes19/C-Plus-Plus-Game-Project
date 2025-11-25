#include "Projectiles.h"
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cmath>


/////////////////////////Projectiles-Klassen//////////////////////////////////
Projectiles::Projectiles(float deg, float pow, int ammo, float dmg, float r)
    :degree(deg),power(pow),ammunution(ammo),damage(dmg),radius(r),speed(0.01f),
      oscillate(false),width(false),state(0)
{

    if (!texture.loadFromFile("arrow.jpg"))
    {
	std::cout << "Fel:" << std::endl;
    }

     if (!kofot_texture.loadFromFile("kofot.png"))
    {
	std::cout << "Fel:" << std::endl;
    }

    sight.setTexture(texture);
    sight.setScale(0.1,0.1);
    sight.setPosition(0,560);
    
	kofot.setTexture(kofot_texture);
    kofot.setScale(0.05,0.05);
    kofot.setPosition(20,540);



}

float Projectiles::area_damage()
{

    return 10.0f;
}

bool Projectiles::empty_ammo()
{
    return true;
}

void Projectiles::setup()
{



}

void Projectiles::update_input(sf::Event &event)
{	
	if ( event.type == sf::Event::KeyPressed )
	    	{

			if ( event.key.code == sf::Keyboard::Space)
			{
		  	 	state += 1;
			}
		}
}
void Projectiles::shoot()
{

if ( state == 0 )
	{
	   
	 	   
	    if ( degree < 280 )
	    {
		oscillate = false;     
	    }

	    if ( oscillate  == false )
	    {
		degree += speed;
	    }

	    if ( degree > 360)
	    {
		oscillate = true;
	    }

	    if ( oscillate  == true)
	    {

		degree -= speed;
	    }
       

	}
	if ( state == 1 )

	{
	    if ( power < 0.05 )
	    {
		width = false;
	
	    }
	    if ( width == false)
	    {
		power += 0.0001;
	    }

	    if ( power > 0.5)
	    {
		width = true;
	
	    }
	    if ( width == true)
	    {
		power -= 0.0001;

	    }
	    
	}
	  sight.setRotation(degree);
	  sight.setScale(power, 0.1);

    
}

void Projectiles::draw(sf::RenderWindow &window)
{
	window.draw(sight);
	window.draw(kofot);
	
}

sf::Vector2f Projectiles:: projectile_calculate()
{
    //Ta in angle, för vinkeln och x_arrow för kraften
    // Vinkeln kan vi räkna ut genom att ta 360 - angle
    // X-arrow är ett flytall mellan 0 och 1?

     float real_angle = 360 - degree;

	 // time == t
	 
	 float v_y = sin(real_angle) * power;
	 float v_x = cos(real_angle) * power;





	
 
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




/*
int main()
{

    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");

    Projectiles p(360.f, 0.1f, 5, 10.f, 5.f);
	sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
			float time = clock.restart().asSeconds();
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            p.update_input(event);
        }

        p.shoot();

        window.clear(sf::Color::White);
        p.draw(window);
        window.display();
		p.projectile_calculate();
    }
		
}

*/
  
