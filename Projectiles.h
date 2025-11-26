#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include "gameobjects.h"

class Projectiles : public GameObjects
{

public:

    Projectiles(float deg, float pow, int ammo, float dmg, float r);

    float virtual area_damage();
    bool empty_ammo();
    void shoot(sf::Time &dt);
    void projectile_calculate(sf::Time &dt );
    void setup();
    
    
    // Dessa ska du fixa så du kan ärva !
    void handle(const sf::Event&) override; 
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

    sf::FloatRect bounds() const override;
    sf::Vector2f get_position() const override;
    void set_position(const sf::Vector2f& new_pos) override;


protected:

    float degree;
    float power;
    int ammunution;
    float damage;
    float radius;

    float speed;
    bool oscillate;
    bool width;
    int state;
    bool fired{false};

    sf::Sprite sight;
    sf::Sprite kofot;
    sf::Texture texture;
    sf::Texture kofot_texture;


    float v_y{0};
	float v_x{0};
    float x_movement{0};
	float y_movement{0}; 


};


class Bomb :public Projectiles
{
public:
    Bomb(float deg, float pow);
    bool bounce();
    float area_damage() override;


};

class Missile : public Projectiles
{
public:
    Missile(float deg, float pow);
    float area_damage() override;
    
};


class Split : public Projectiles
{
public:
    Split(float deg, float pow);
    bool have_splitted();
    sf::Vector2f get_split_position();
    void split_fire();
    float area_damage() override;
   

};

class Defualt_Weapon : public Projectiles
{

public:
    Defualt_Weapon(float deg, float pow);
    float area_damage() override;


};
