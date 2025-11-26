#include "Projectiles.h"
#include "Projectiles.cc"
#include "gameobjects.h"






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

float Split::area_damage()
{
	return 20;

}
