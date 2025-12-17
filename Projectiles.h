#pragma once
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include "gameobjects.h"
#include <vector>

class Projectiles : public GameObjects
{

public:

    Projectiles(float deg, float pow, int ammo, float dmg,int player);

    float area_damage();
    bool empty_ammo() const;
    void shoot(sf::Time &dt);
    void projectile_calculate(sf::Time &dt );
    void setup();
    void new_shot();
    int get_ammo() const;
    bool parseBool(const std::string& value);

   
    bool have_collieded() const;
    void handle(const sf::Event&) override; 
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
    void fetch_player_pos(sf::Vector2f fetch_pos);

    
    sf::Vector2f get_position() const override;
    void set_position(const sf::Vector2f& new_pos) override;
    int return_state() override;

    void virtual spawn_projectile();

    virtual void show_ammo() = 0;

protected:

    float degree;
    float power;
    int ammunition;
    float damage;
    float speed{};
    bool oscillate{};
    bool width{};
    int state;
    

    int player;
   
    sf::Sprite sight;
    sf::Texture texture;
    sf::Sprite sprite;
    bool drop;
    bool collided;

    
    float spriteScale{};
    int ammotextSize{};
    float ammotextThickness{};
    float gravity{};
    float pi{};
    bool fired{};
    float v_y{};
	float v_x{};
    float x_movement{};
	float y_movement{};
    float y_movement_no_gravitation{};
    sf::Vector2f player_pos{}; 
    sf::Font font{};
	sf::Text ammoText{};
  


};


class Bomb :public Projectiles
{
public:
    Bomb(float deg, float pow, int player);
    void bounce();
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event&) override; 
    void update(sf::Time dt) override;
    void set_turn(int state) override;
    sf::FloatRect bounds() const override;
    void spawn_projectile() override;
    void give_bounce(sf::Time dt);
    void explode();
    bool has_bounced{false};

    void show_ammo() override;
private:
    sf::Sprite bomb2;
    sf::Texture bomb2_texture;

    sf::Sprite explodes;
    sf::Texture explodes_texture;

    int floor_hit{0};
    bool exploding{false};
    int ammo{};
    int dmg{};
    float bomb2scale{};
    int explodesscale{};
    float v_ypos{};
    float v_xpos{};
    int bomb2pos{};
    float gravity{};    
};

class Missile : public Projectiles
{
public:
    Missile(float deg, float pow,int player);
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;
    void set_turn(int state) override;
    sf::FloatRect bounds() const override;
    void spawn_projectile() override;
    void turned();
    void shoot_missile();
    void show_ammo() override;
private:
    sf::Sprite missile;
    sf::Texture missile_texture;

    sf::Vector2f direction;
    float angle{};
    bool turn{};
    bool has_been_true{};
    float spawn_angle_P1{};
    float spawn_angle_P2{};
    float dive{};
    float speed_missile{};
   


    
    
};


class Split : public Projectiles
{
public:
    Split(float deg, float pow,int player);
    bool have_splitted();
    sf::Vector2f get_split_position();
    void split_fire();
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;
    void set_turn(int state) override;    
    void spawn_projectile() override;
    void gogogo();
    std::vector<sf::FloatRect> return_split_pos();
    void remove_splits(int index);
    int return_collision_amount();

    void show_ammo() override;
    sf::FloatRect bounds() const override;

    void drop_missiles();


   
private:
    sf::Sprite drone;
    sf::Sprite missile_left;
    sf::Sprite missile_center;
    sf::Sprite missile_right;
    sf::Texture drone_texture;
    sf::Texture missile_texture;
    sf::Vector2f drone_pos;
    
    std::vector<sf::FloatRect> missil_bounds{};
    sf::Vector2f missile_left_velocity;
    sf::Vector2f missile_center_velocity;
    sf::Vector2f missile_right_velocity;

    bool prep_missiles{};
    bool pressed_R{};
    int collision_amount{0};
    float dronescale{};
    float missilelcrscale{};
    int lvelo{};
    int cvelo{};
    int rvelo{};
    int moveangle{};
    int outofrange{};



};

class Default_Weapon : public Projectiles
{

public:
    Default_Weapon(float deg, float pow,int player);
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& e) override; 
    void update(sf::Time dt) override;
    void set_turn(int set_state);
    sf::FloatRect bounds() const override;
    void spawn_projectile() override;

    void show_ammo() override;
private:

    sf::Sprite kofot;
    sf::Texture kofot_texture;
    float speed_multiplier{};
    float rotation_speed{};
};
