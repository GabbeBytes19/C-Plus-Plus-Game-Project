#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include "gameobjects.h"

class Projectiles : public GameObjects
{

public:

    Projectiles(float deg, float pow, int ammo, float dmg, float r);

    float virtual area_damage();
    //float virtual area_damage();
    bool empty_ammo();
    void shoot(sf::Time &dt);
    void projectile_calculate(sf::Time &dt );
    void setup();
    void new_shot();
    
    
   
   
    void handle(const sf::Event&) override; 
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

    sf::FloatRect bounds() const override;
    sf::Vector2f get_position() const override;
    void set_position(const sf::Vector2f& new_pos) override;
    void set_turn(int state) override;
    int return_state() override;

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
    int player;


    sf::Sprite sight;

    sf::Texture texture;


    sf::Sprite sprite;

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
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event&) override; 
    void update(sf::Time dt) override;
    void set_turn(int state) override;

public:
    sf::Sprite bomb2;
    sf::Texture bomb2_texture;


};

class Missile : public Projectiles
{
public:
    Missile(float deg, float pow);
    float area_damage() override;
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;
    bool bounce();
    void set_turn(int state) override;
<<<<<<< Updated upstream


=======
    sf::FloatRect bounds() const override;
    void spawn_projectile() override;
    void show_ammo() override;
    bool bounce();
>>>>>>> Stashed changes
private:
    sf::Sprite missile;
    sf::Texture missile_texture;
  
    
};


class Split : public Projectiles
{
public:
    Split(float deg, float pow);
    bool have_splitted();
    sf::Vector2f get_split_position();
    void split_fire();
    float area_damage() override;
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;
   
private:
    sf::Sprite drone;
    sf::Sprite missile_left;
    sf::Sprite missile_center;
    sf::Sprite missile_right;
    sf::Texture drone_texture;
    sf::Texture missile_texture;

};

class Default_Weapon : public Projectiles
{

public:
    Default_Weapon(float deg, float pow);
    float area_damage() override;
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;

public:

    sf::Sprite kofot;
    sf::Texture kofot_texture;

};
