#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

class Projectiles
{

public:

    Projectiles(float deg, float pow, int ammo, float dmg, float r);

    float area_damage();
    bool empty_ammo();
    void shoot();
    sf::Vector2f projectile_calculate();
    void update_input(sf::Event &event);
    void setup();
    void draw(sf::RenderWindow &window); //blir render istället.
    
    // Dessa ska du fixa så du kan ärva !
    //void handle(sf::Event& event) override; 
    //void update(sf::Time dt) override;
    //void render(sf::RenderWindow& window) override;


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

    sf::Sprite sight;
    sf::Sprite kofot;
    sf::Texture texture;
    sf::Texture kofot_texture;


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
