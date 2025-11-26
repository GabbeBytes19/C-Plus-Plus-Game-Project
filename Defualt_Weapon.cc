#include "Projectiles.h"
#include "Projectiles.cc"
#include "gameobjects.h"







Defualt_Weapon::Defualt_Weapon(float deg, float pow)
    :Projectiles(deg,pow,10000000,10,15)
{}


float Defualt_Weapon::area_damage()
{
	return 20;

}