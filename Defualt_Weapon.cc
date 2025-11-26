#include "Projectiles.h"
#include "Projectiles.cc"
#include "gameobjects.h"







Defualt_Weapon::Defualt_Weapon(float deg, float pow)
    :Projectiles(deg,pow,10000000,10,15)
{
    if (!kofot_texture.loadFromFile("kofot.png"))
    {
    std::cout << "Fel:" << std::endl;
    }
    sight.setScale(0.1,0.1);
    sight.setPosition(0,560);
    
	kofot.setTexture(kofot_texture);
    kofot.setScale(0.05,0.05);
    kofot.setPosition(20,540);
	kofot.setOrigin(size.x/2, size.y/2);

}


float Defualt_Weapon::area_damage()
{
	return 20;

}