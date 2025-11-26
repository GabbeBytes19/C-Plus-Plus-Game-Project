#include "Projectiles.h"
#include "Projectiles.cc"
#include "gameobjects.h"









Bomb::Bomb(float deg, float pow)
    :Projectiles(deg,pow,5,50,30)
{}

bool Bomb::bounce()
{

    return true;
}

float Bomb::area_damage()
{
	return 50;

}
