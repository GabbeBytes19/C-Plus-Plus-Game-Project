#include "Projectiles.h"
#include "Projectiles.cc"
#include "gameobjects.h"









Missile::Missile(float deg, float pow)
    :Projectiles(deg,pow,5,30,20)
{}


float Missile::area_damage()
{
	return 30;

}