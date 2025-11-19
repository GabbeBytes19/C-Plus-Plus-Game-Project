#include <SFML/System.hpp>
#pragma once
class Projectiles
{

public:

    Projectiles(float deg, float pow, int ammo, float dmg, float r);

    float area_damage();
    bool empty_ammo();
    void shoot();
    sf::Vector2f projectile_calculate();


protected:

    float degree;
    float power;
    int ammunution;
    float damage;
    float radius;

};


class Bomb :public Projectiles
{
public:
    Bomb(float deg, float pow);
    bool bounce();


};

class Missile : public Projectiles
{
public:
    Missile(float deg, float pow);
    
};


class Split : public Projectiles
{
public:
    Split(float deg, float pow);
    bool have_splitted();
    sf::Vector2f get_split_position();
    void split_fire();
   

};

class Defualt_Weapon : public Projectiles
{

public:
    Defualt_Weapon(float deg, float pow);


};
