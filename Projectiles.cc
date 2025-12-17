#include "Projectiles.h"
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cmath>
#include <math.h>
#include <numbers>
#include <random>
#include <sstream>
#include <fstream>



/////////////////////////Projectiles-Klassen//////////////////////////////////
Projectiles::Projectiles(float deg, float pow, int ammo, float dmg,int players)
    :degree(deg),power(pow),ammunition(ammo),damage(dmg),speed(),
      oscillate(),width(),state(-1),player{players},sight{},texture{},player_pos{}, font{}, ammoText{}
{
    if (!texture.loadFromFile("images/arrow.png"))
    {
	std::cout << "Fel:" << std::endl;
    }
		std::ifstream file{"Projectiles.txt"};
		std::string row{};
		std::string name{};
		std::string value{};

	if (!file) 
	{
    	throw std::logic_error("Kunde inte öppna filen för Projectiles värde");
	}

	while (std::getline(file, row))
	{
		std::stringstream ss{row};
		ss >> name >> value;

		if (name == "speed")
			speed = std::stof(value);

		else if (name == "oscillate")
			oscillate = parseBool(value);

		else if (name == "width")
			width = parseBool(value);

		else if (name == "spriteScale")
			spriteScale = std::stof(value);

		else if (name == "ammotextSize")
			ammotextSize = std::stoi(value);

		else if (name == "ammotextThickness")
			ammotextThickness = std::stof(value);

		else if (name == "gravity")
			gravity = std::stof(value);

		else if (name == "pi")
			pi = std::stod(value);

		else if (name == "fired")
			fired = parseBool(value);

		else if (name == "v_y")
			v_y = std::stoi(value);
		
		else if (name == "v_x")
			v_x = std::stoi(value);

		else if (name == "x_movement")
			x_movement = std::stoi(value);

		else if (name == "y_movement")
			y_movement = std::stoi(value);

		else if (name == "y_movement_no_gravitation")
			y_movement_no_gravitation = std::stoi(value);
	}


    sight.setTexture(texture);
	sf::Vector2u size = texture.getSize();
	sight.setPosition(player_pos.x,player_pos.y);
  	sight.setOrigin(0, size.y / 2);
	sprite.setScale(spriteScale, spriteScale);
	if(!font.loadFromFile("images/font.ttf"))
    {
        throw std::runtime_error("Kunde inte ladda font för ammo");
    }
	ammoText.setFont(font);
	ammoText.setCharacterSize(ammotextSize);
	ammoText.setOutlineThickness(ammotextThickness);
	ammoText.setOutlineColor(sf::Color::Black);
	ammoText.setFillColor(sf::Color::White);
}
bool Projectiles::have_collieded() const
{
	return collided;
}
bool Projectiles::parseBool(const std::string& value)
{
	if(value == "false")
	{
		return false;
	}
	else
	{
		return true;
	}
    
}
void Projectiles::show_ammo() 
{}


sf::Vector2f Projectiles::get_position() const
{
	return sprite.getPosition();
}

void Projectiles::set_position(const sf::Vector2f& /*new_pos*/)
{}

float Projectiles::area_damage()
{
    return damage;
}

bool Projectiles::empty_ammo() const
{
	return ammunition == 0;
	
}
void Projectiles::setup()
{}

void Projectiles::handle(const sf::Event& event)
{	
	if ( event.type == sf::Event::KeyPressed )

		{	
			if( ammunition > 0)
			{
				if ( event.key.code == sf::Keyboard::Space)
				{	
					if (!fired)
					{
						state += 1;
					}				
				}
			}
			
			if ( ammunition == 0)
			{
				state = 0;
			}
		}
}

void Projectiles::update(sf::Time dt)
{
	shoot(dt);
}

void Projectiles::render(sf::RenderWindow& window)
{
	if(state < 2 and ammunition > 0)
	{
		window.draw(sight);
	}
	if(state == 0)
	{
		window.draw(ammoText);
	}
}

void Projectiles::projectile_calculate(sf::Time &dt )

{	
	if ( player == 1)
	{	
		x_movement = (v_x * dt.asSeconds());
		y_movement = -(v_y * dt.asSeconds() - (gravity* dt.asSeconds() * dt.asSeconds())*0.5);
		v_y -= gravity * dt.asSeconds();
	}
	if ( player == 2)
	{
		x_movement = (v_x * dt.asSeconds());
		y_movement_no_gravitation = v_y * dt.asSeconds();
		y_movement = (v_y* dt.asSeconds() - (gravity* dt.asSeconds() * dt.asSeconds())*0.5);
		v_y -= gravity * dt.asSeconds();
	}
	sprite.move(x_movement,y_movement);
}

void Projectiles::shoot(sf::Time &dt)
{
	if ( state == 0 )
	{		
	    if ( degree < 280 )
	    {
			oscillate = false;     
	    }

	    if ( oscillate  == false )
	    {
			degree += speed;
	    }

	    if ( degree > 360)
	    {
			oscillate = true;
	    }

	    if ( oscillate  == true)
	    {

			degree -= speed;
	    }

	
		if ( player == 1)
		{
        	sight.setRotation(degree);
		}
		
		if ( player == 2)
		{
			sight.setRotation(180.f - degree);

		}
	}
	if ( state == 1 )

	{
	    if ( power < 0.5 )
	    {
			width = false;
	
	    }
	    if ( width == false)
	    {
			power += 0.001;
	    }

	    if ( power > 1.5)
	    {
			width = true;
	
	    }
	    if ( width == true)
	    {
			power -= 0.001;

		}
		if ( player == 1)
		{
        	sight.setScale(power, 1);
		}
		
		if ( player == 2)
		{
			
			sight.setScale(power, 1);
			sight.setRotation(180.f - degree);
		}	     
	}
	if (state == 2)
	{	
		sight.setScale(1,1);

		if ( fired == false)
		{
			float real_angle = 360 - degree;
			float radius_angle = real_angle * pi/ 180.f;
			v_y = std::sin(radius_angle) * power*50;
			v_x = std::cos(radius_angle) * power*50;		
			ammunition -= 1;
			//std::cout <<   ammunition <<"nu prinvar vi ammunution här nere vid shhot" << std::endl;
			fired = true;
		}
		
		projectile_calculate(dt);
		
	}
}
void Projectiles::new_shot()
{	
	if( state  == -1)
	{
		fired = false;	
		if (player == 1)
		{	
			sight.setPosition(player_pos.x,player_pos.y);

		} 
		if ( player == 2)
		{

			sight.setPosition(player_pos.x,player_pos.y);

		}
	}
}

int Projectiles::return_state()
{
	return state;
}

void Projectiles::fetch_player_pos(sf::Vector2f fetch_pos)
{
	player_pos = fetch_pos;
}

void Projectiles::spawn_projectile()
{
	if(ammunition > 0)
	{
	sprite.setPosition(player_pos.x-20,player_pos.y-20);
	sight.setPosition(player_pos);
	}
}

////////////////////////////////ALLA DESSA LIGER I EGNA CC-FILER/////////////////////
////////////////////////////////ALLA DESSA LIGER I EGNA CC-FILER/////////////////////

//////////////////////////////Bomb-Klassen/////////////////////

Bomb::Bomb(float deg, float pow,int players)
    :Projectiles(deg,pow,0,0,players)
{
 if (!bomb2_texture.loadFromFile("images/bomb2.png"))
    {
		std::cout << "Fel:" << std::endl;
    }
 if(!explodes_texture.loadFromFile("images/explodes.png"))

	{
		std::cout << "Fel:" << std::endl;
	}
	std::ifstream file{"bomb.txt"};
		std::string row{};
		std::string name{};
		std::string value{};

	if (!file)
	{
		throw std::logic_error("Kunde inte öppna filen för Bomb värden");
	}

	while (std::getline(file, row))
	{
		std::stringstream ss{row};
		ss >> name >> value;

		if (name == "ammo")
			ammunition = std::stoi(value);

		else if (name == "dmg")
			damage = std::stof(value);

		else if (name == "bomb2scale")
			bomb2scale = std::stof(value);

		else if (name == "explodesscale")
			explodesscale = std::stof(value);

		else if (name == "v_ypos")
			v_ypos = std::stof(value);

		else if (name == "v_xpos")
			v_xpos = std::stof(value);

		else if (name == "bomb2pos")
			bomb2pos = std::stoi(value);

		else if (name == "gravity")
			gravity = std::stof(value);
	}

    bomb2.setTexture(bomb2_texture);
    bomb2.setScale(0.05,0.05);

	sf::Vector2u size = explodes_texture.getSize();
	explodes.setOrigin(size.x / 2.f, size.y / 2.f);

    explodes.setTexture(explodes_texture);
    explodes.setScale(10,10);
}

 void Bomb::render(sf::RenderWindow& window)
 {
	window.draw(bomb2);
	if(exploding)
	{
		window.draw(explodes);
	}
	Projectiles::render(window);
 }

 void Bomb::handle(sf::Event const& event)
 {
	Projectiles::new_shot();
	if (state == -1 or state == 0)
	{
		spawn_projectile();
		bomb2.setPosition(player_pos.x,player_pos.y-50); //
	
	}
	Projectiles::handle(event);
}

void Bomb::show_ammo()
{
	sf::Vector2f projPos{bomb2.getPosition()};
	ammoText.setPosition(projPos.x, projPos.y);
	ammoText.setString(std::to_string(ammunition));
}

void Bomb::update(sf::Time dt)
{
	Projectiles::update(dt); 
	if( player == 1)
	{
		
		bomb2.move(x_movement*5,y_movement*5);

	}
	if ( player == 2)
	{
		bomb2.move(-x_movement*5,-y_movement*5);
			
	}

	if(state == 0)
	{
		show_ammo();
	}
}
void Bomb::bounce()
{
	//std::cout << has_bounced << std::endl;
	//std::cout << floor_hit << std::endl;

	has_bounced = false;
	floor_hit += 1;
	if (floor_hit == 1)
	{
		sf::Vector2f positions = bomb2.getPosition();
		bomb2.setPosition(positions.x,positions.y - 70); 
		v_y = -v_y *v_ypos;
		v_x = v_x * v_xpos;	
	}
	else if(floor_hit == 2)
	{
		sf::Vector2f positions = bomb2.getPosition();
		bomb2.setPosition(positions.x,positions.y - 40); 
		v_y = -v_y *v_ypos;
		v_x = v_x * v_xpos;

	}
	else if( floor_hit ==  3)
	{	
		sf::Vector2f last_pos{ bomb2.getPosition()};
		bomb2.setPosition(-1000,-1000);
		explodes.setPosition(last_pos);
    	exploding = true;
		explode();
	}
}

void Bomb::explode()
{
	floor_hit = 0;
	has_bounced = true;
}
void Bomb::give_bounce(sf::Time dt)
{
	x_movement = (v_x * dt.asSeconds());
	y_movement = -1 * (v_y* dt.asSeconds() - (gravity* dt.asSeconds() * dt.asSeconds())*0.5);
	v_y -= gravity * dt.asSeconds();
	bomb2.move(x_movement,y_movement);

}

void Bomb::set_turn(int set_state)
{
	state = set_state;
}

sf::FloatRect Bomb::bounds() const
{
	return bomb2.getGlobalBounds();
}

void Bomb::spawn_projectile()
{
	bomb2.setPosition(player_pos.x,player_pos.y -55);
	Projectiles::spawn_projectile();
}
//////////////////////////////Missile-Klassen/////////////////////

Missile::Missile(float deg, float pow,int players)
    :Projectiles(deg,pow,0,0,players)
{	

	if (!missile_texture.loadFromFile("images/missile.png"))
    {
	std::cout << "Fel:" << std::endl;
    }


	std::ifstream file{"Missile.txt"};
    std::string rad{};
    std::string name{};
    std::string value{};

    if (!file) 
    {
        throw std::logic_error("Kunde inte öppna filen för Misseiles värde");
    }

    while(getline(file, rad))
    {
        std::stringstream ss{rad};
        ss >> name >> value;
		if (name == "ammunition") ammunition= std::stoi(value);
		else if (name == "damage") damage = std::stoi(value);
		else if (name == "dive") dive = std::stof(value);
		else if (name == "speed_missile") speed_missile = std::stoi(value);
		else if (name == "spawn_angle_P1") spawn_angle_P1 = std::stoi(value);
		else if (name == "spawn_angle_P2") spawn_angle_P2 = std::stoi(value);
		else if (name == "turn") 
		{
			if(value == "false")
			{
				turn = false;
			}
			else
			{
				turn = true;
			}

		}

		else if(name == "has_been_true") 
		{
			if(value == "false")
				{
					has_been_true = false;
				}
				else
				{
					has_been_true = true;
				}
		}
		else if(name == "angle") angle = std::stoi(value);

    }
	missile.setTexture(missile_texture);
    missile.setScale(0.1,0.1);
}

void Missile::show_ammo()
{
	sf::Vector2f projPos{missile.getPosition()};
	ammoText.setPosition(projPos.x - 60.f, projPos.y);
	ammoText.setString(std::to_string(ammunition));
}

void Missile::render(sf::RenderWindow& window)
{
	window.draw(missile);
	window.draw(ammoText);
	Projectiles::render(window);
}

void Missile::handle(const sf::Event& e)
{
	Projectiles::new_shot();
	//std::cout << state << std::endl;
	if( e.key.code == sf::Keyboard::Space)
	{
		if (state == 2)
		{
			turn = true;
		}
		else 
		{
			if (state == -1 or state == 0)
			{
			spawn_projectile();
			}
			Projectiles::handle(e);
		}
	}

}

void Missile::shoot_missile()
{ 
	float angle_rad = degree * 3.14159f / 180.f;
	direction.x = std::cos(angle_rad);
	direction.y = std::sin(angle_rad);
	if(player == 2)
	{
		direction.x = -std::abs(direction.x);
		direction.y = -std::abs(direction.y);
	}
	else if(player == 1)
	{
		direction.y = -std::abs(direction.y);
	}
}

void Missile::update(sf::Time dt)
 {	
		if( state != 2)
		{
			if(state == 0)
			{
				show_ammo();
			}
			Projectiles::update(dt); 
			return;
		}
		turned();	
		
		float speeds = power * speed_missile;
		missile.move(direction * speeds * dt.asSeconds() );
		
		angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
   		
		if( direction.y > 0)
		{
			missile.setRotation(angle + 90.f);
		}	
		else
		{
			if( player == 1)		
			{	
				missile.setRotation(360 - angle); //Funkar				
			}
			else if(player == 2)
			{
				missile.setRotation(180-angle);
			}
		}
		std::cout << angle << "Kolla vi står i Missiles::update och kollar angle" << std::endl;
}

void Missile::turned()
{	
	if( turn == true)
	{	std::cout << "kolla turn blev true och vi står i missile" << std::endl;
		//float dive = 2.5f;
		if(player == 1)
		{
			direction.x = dive;
			direction.y = dive;
		} 
		else if( player == 2)
		{
			direction.x = -dive;
			direction.y = dive;
		}	
	}
	if( !has_been_true)
	{
		ammunition -= 1;
		has_been_true = true;
	}
	turn = false;
}

void Missile::set_turn(int set_state)
{ 
	state = set_state;
	has_been_true = false;
}

sf::FloatRect Missile::bounds() const
{
	return missile.getGlobalBounds();
}

void Missile::spawn_projectile()
{ 	
	sf::Vector2u size = missile_texture.getSize();
	missile.setOrigin(size.x/2, size.y/2);

	if(player == 1)
	{		
		missile.setPosition(player_pos.x+40,player_pos.y-60);
	}
	else
	{
		missile.setPosition(player_pos.x-40,player_pos.y-60);
	}
	if( fired == false)
	{
		if (player == 1) 
		{
			missile.setRotation(spawn_angle_P1);
		}
		if(player == 2)
		{
			missile.setRotation(spawn_angle_P2);
		}
	}
	shoot_missile();
	Projectiles::spawn_projectile();
}

//////////////////////////////Split-Klassen/////////////////////


Split::Split(float deg, float pow,int players)
    :Projectiles(deg,pow,0, 0, players), prep_missiles{}, pressed_R{}
{

	if (!drone_texture.loadFromFile("images/drone.png"))
    {
		std::cout << "Fel:" << std::endl;
    }

	if (!missile_texture.loadFromFile("images/missile.png"))
    {
		std::cout << "Fel:" << std::endl;
    }
	std::ifstream file{"split.txt"};
		std::string row{};
		std::string name{};
		std::string value{};

		if (!file)
		{
			throw std::logic_error("Kunde inte öppna filen för Split värden");
		}

		while (std::getline(file, row))
		{
			std::stringstream ss{row};
			ss >> name >> value;

			if (name == "ammo")
				ammunition = std::stoi(value);

			else if (name == "dmg")
				damage = std::stof(value);

			else if (name == "prep_missiles")
				prep_missiles = parseBool(value);

			else if (name == "pressedR")
				pressed_R = parseBool(value);

			else if (name == "dronescale")
				dronescale = std::stof(value);

			else if (name == "missilelcrscale")
				missilelcrscale = std::stof(value);

			else if (name == "lvelo")
				lvelo = std::stoi(value);

			else if (name == "cvelo")
				cvelo = std::stoi(value);

			else if (name == "rvelo")
				rvelo = std::stoi(value);

			else if (name == "moveangle")
				moveangle = std::stoi(value);

			else if (name == "outofrange")
				outofrange = std::stoi(value);
		}

	drone.setTexture(drone_texture);
    drone.setScale(dronescale, dronescale);
    
	sf::Vector2u size_missile = missile_texture.getSize();
	
  	missile_left.setOrigin(size_missile.x/2, size_missile.y / 2);
	missile_center.setOrigin(size_missile.x/2, size_missile.y / 2);
	missile_right.setOrigin(size_missile.x/2, size_missile.y / 2);

	missile_left.setTexture(missile_texture);
	missile_left.setScale(missilelcrscale, missilelcrscale);
	
	missile_center.setTexture(missile_texture);
	missile_center.setScale(missilelcrscale, missilelcrscale);
	
	missile_right.setTexture(missile_texture);
	missile_right.setScale(missilelcrscale, missilelcrscale);
}

void Split::render(sf::RenderWindow& window)
{
    window.draw(drone);

    if (pressed_R == true)
    {
		window.draw(missile_left);
        window.draw(missile_center);
        window.draw(missile_right);
    }

    Projectiles::render(window);
}

void Split::handle(const sf::Event& e)
{
	Projectiles::new_shot();
	if (e.type == sf::Event::KeyPressed)
    {
		if ( e.key.code == sf::Keyboard::Space)
		{

			if(state == 2)
			{
				if(!pressed_R) //vi måste sätta press_R == false sen!!
				{
				gogogo();
				drop = true;
				pressed_R = true;
				}
			}
			else
			{
				if (state == -1 or state == 0 )
				{
					spawn_projectile();
				}
				Projectiles::handle(e);
			}
		}
	}
	
}

void Split::show_ammo()
{
	sf::Vector2u size = texture.getSize();
	sf::Vector2f projPos{drone.getPosition()};
	ammoText.setPosition(projPos.x + size.x/2, projPos.y);
	ammoText.setString(std::to_string(ammunition));
}

void Split::drop_missiles()
{
	if(prep_missiles == true)
	{
		missile_left_velocity.x = std::cos(lvelo);
		missile_left_velocity.y = std::sin(lvelo);

		missile_center_velocity.x = std::cos(cvelo);
		missile_center_velocity.y = std::sin(cvelo);

		missile_right_velocity.x = std::cos(rvelo);
		missile_right_velocity.y = std::sin(rvelo);

		missile_left_velocity.x = std::abs(missile_left_velocity.x);
		missile_left_velocity.y = std::abs(missile_left_velocity.y);

		missile_center_velocity.x = std::abs(missile_center_velocity.x);
		missile_center_velocity.y = std::abs(missile_center_velocity.y);

		missile_right_velocity.x = std::abs(missile_right_velocity.x);
		missile_right_velocity.y = std::abs(missile_right_velocity.y);
		if (player == 1)
		{
			missile_left.move(missile_left_velocity.x *1, missile_left_velocity.y * 1);
			missile_center.move(missile_center_velocity.x *1, missile_center_velocity.y *1);
			missile_right.move(missile_right_velocity.x *1, missile_right_velocity.y *1);
		}
		else if (player == 2)
		{
			missile_left.move(cos(moveangle)*missile_left_velocity.x *1, sin(moveangle)*missile_left_velocity.y * 1);
			missile_center.move(cos(moveangle)*missile_center_velocity.x *1, sin(moveangle)*missile_center_velocity.y *1);
			missile_right.move(cos(moveangle)*missile_right_velocity.x *1, sin(moveangle)*missile_right_velocity.y *1);
		}
	}
	else
	{
		sf::Vector2f temp_v{0,0};
		missile_left_velocity = temp_v;
		missile_center_velocity = temp_v;
		missile_right_velocity = temp_v;

	}

}

	
void Split::update(sf::Time dt)
{ 
    Projectiles::update(dt);
	drop_missiles();

	if(state == 0)
	{
		show_ammo();
	}
	
    if (!pressed_R)
    {
        if (player == 1)
            drone.move(x_movement * 10, y_movement * 10);
        else
            drone.move(-x_movement * 10, -y_movement * 10);
    }
}

void Split::set_turn(int set_state)
{
	state = set_state;
}

sf::FloatRect Split::bounds() const
{
	return drone.getGlobalBounds();

}

std::vector<sf::FloatRect> Split::return_split_pos()
{
	std::vector<sf::FloatRect> temp_bound{};
	if (pressed_R)
    {
		temp_bound.push_back(missile_left.getGlobalBounds());
		temp_bound.push_back(missile_center.getGlobalBounds());
		temp_bound.push_back(missile_right.getGlobalBounds());
	}
	return temp_bound;
}

void Split::remove_splits(int index)
{
	if(index == 0)
	{
		missile_left.setPosition(outofrange,outofrange);
	}
	else if(index == 1)
	{
		missile_center.setPosition(outofrange,outofrange);
	}
	else if (index == 2)
	{
		missile_right.setPosition(outofrange,outofrange);
	}
	collision_amount += 1;
}

int Split::return_collision_amount()
{
	return collision_amount;
}


void Split::gogogo()
{	sf::Vector2f drone_poses{drone.getPosition()};
	missile_left.setPosition( drone_poses.x +55,drone_poses.y + 70);
	missile_left.setRotation(130);
	missile_center.setPosition( drone_poses.x +55,drone_poses.y + 70);
	missile_center.setRotation(130);
	missile_right.setPosition( drone_poses.x +55,drone_poses.y + 70) ;
	missile_right.setRotation(130);
	if (player == 2)
	{
		missile_left.setRotation(220);
		missile_center.setRotation(220);
		missile_right.setRotation(220);
	}
	drone.setPosition( drone_poses);
	prep_missiles = true;
	
}

void Split::spawn_projectile()

{   
	collision_amount = 0;
	pressed_R = false;
	//prep_missiles = false; 
	//drop = false;
	//std::cout << "kolla drop är false i SPlit" << std::endl;
	drone.setPosition(player_pos.x,player_pos.y -170);
	Projectiles::spawn_projectile();
}

//////////////////////////////Default_Weapon-Klassen/////////////////////

Default_Weapon::Default_Weapon(float deg, float pow, int players)
    :Projectiles(deg,pow,0,0,players)
{
	if(player == 2)
	{
		if (!kofot_texture.loadFromFile("images/kofot.png"))
		{
		std::cout << "Fel:" << std::endl;
		}
		kofot.setTexture(kofot_texture);
    	kofot.setScale(0.1,0.1);
	}
	else
	{
		if (!kofot_texture.loadFromFile("images/book.png"))
		{
		std::cout << "Fel:" << std::endl;
		}

		kofot.setTexture(kofot_texture);
    	kofot.setScale(0.9,0.9);
	}
	
		std::ifstream file{"Defualt_Weapon.txt"};
		std::string rad{};
		std::string name{};
		std::string value{};

    if (!file) 
    {
        throw std::logic_error("Kunde inte öppna filen för Default_Weapon värde");
    }

    while(getline(file, rad))
    {
        std::stringstream ss{rad};
        ss >> name >> value;
		if (name == "ammunition") ammunition= std::stoi(value);
		else if (name == "damage") damage = std::stoi(value);
		else if (name == "speed_multiplier") speed_multiplier = std::stoi(value);
		else if(name == "rotation_speed") rotation_speed = std::stof(value);

	}
	if( player == 1)
	{
		
		kofot.setPosition(player_pos.x,player_pos.y-600);

	}
	if ( player == 2)
	{

		kofot.setPosition(player_pos.x,player_pos.y-100);
	}
	ammoText.setString("8");
	sf::FloatRect bounds = ammoText.getLocalBounds();
	ammoText.setOrigin(bounds.width / 2, bounds.height / 2);
	ammoText.setRotation(90);

}


void Default_Weapon::show_ammo()
{
	sf::Vector2f projPos{kofot.getPosition()};
	ammoText.setPosition(projPos.x, projPos.y);
}

void Default_Weapon::render(sf::RenderWindow& window)
{	
	window.draw(kofot);
	Projectiles::render(window);
}

void Default_Weapon::handle(const sf::Event& event)
{	
	Projectiles::new_shot();
	if (state == -1 or state == 0)
	{
		spawn_projectile();
		kofot.setRotation(0.f);
	 }
	Projectiles::handle(event);
}

void Default_Weapon::update(sf::Time dt)
{	Projectiles::update(dt); 

	if ( fired == true )
	{
		kofot.rotate(rotation_speed);
	}

	if( player == 1)
	{
		kofot.move(x_movement*speed_multiplier,y_movement*speed_multiplier);
	}
	if ( player == 2)
	{
		kofot.move(-x_movement*speed_multiplier,-y_movement*speed_multiplier);		
	}

	if(state == 0)
	{
		show_ammo();
	}
}

sf::FloatRect Default_Weapon::bounds() const
{
	return kofot.getGlobalBounds();
}

void Default_Weapon::set_turn(int set_state)
{
	state = set_state;
}

void Default_Weapon::spawn_projectile()
{	
	if( player == 1)
	{
		kofot.setPosition(player_pos.x + 20,player_pos.y -50);
	}
	if (player == 2)
	{
		
		kofot.setPosition(player_pos.x + 20,player_pos.y-90);
	}
	Projectiles::spawn_projectile();
}




