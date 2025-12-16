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


//g++ Projectiles.cc  
//g++ Projectiles.cc gameobjects.cc -lsfml-graphics -lsfml-window -lsfml-system


//g++ Projectiles.cc  
//g++ Projectiles.cc gameobjects.cc -lsfml-graphics -lsfml-window -lsfml-system




/////////////////////////Projectiles-Klassen//////////////////////////////////
Projectiles::Projectiles(float deg, float pow, int ammo, float dmg, float r,int players)
    :degree(deg),power(pow),ammunition(ammo),damage(dmg),radius(r),speed(0.1f),
      oscillate(false),width(false),state(-1),player{players},sight{},texture{},player_pos{}, font{}, ammoText{}
{
    if (!texture.loadFromFile("images/arrow.png"))
    {
	std::cout << "Fel:" << std::endl;
    }

    sight.setTexture(texture);
	//sf::Vector2u size = texture.getSize();

	sf::Vector2u size = texture.getSize();
	
	sight.setPosition(player_pos.x,player_pos.y);
  	sight.setOrigin(0, size.y / 2);
 

	sprite.setScale(0.05,0.05);


	if(!font.loadFromFile("images/font.ttf"))
    {
        throw std::runtime_error("Kunde inte ladda font för ammo");
    }

	ammoText.setFont(font);
	ammoText.setCharacterSize(24);
	ammoText.setOutlineThickness(2.f);
	ammoText.setOutlineColor(sf::Color::Black);
	ammoText.setFillColor(sf::Color::White);
}
bool Projectiles::have_collieded()
{
	return collided;
}


void Projectiles::show_ammo() { }


sf::Vector2f Projectiles::get_position() const
{
	return sprite.getPosition();
}

void Projectiles::set_position(const sf::Vector2f& /*new_pos*/)
{


}


float Projectiles::area_damage()
{
    return damage;
}

bool Projectiles::empty_ammo()
{
	return ammunition == 0;
	
}

void Projectiles::setup()
{

}


void Projectiles::handle(const sf::Event& event)
{	
	//std::cout << ammunition << "Ammo i Projectiles::handle" << std::endl;

	if ( event.type == sf::Event::KeyPressed )

		{	//std::cout << ammunition << "nu har vi tryckt på något och kolla vad ammo är" << std::endl;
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
	//std::cout << state << std::endl;
	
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
	

 	float gravity = 20.f;
 	//float gravity = 9.82;
	


	if ( player == 1)
	{	
		x_movement = (v_x * dt.asSeconds());
		y_movement = -1 * (v_y * dt.asSeconds() - (gravity* dt.asSeconds() * dt.asSeconds())*0.5);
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

	//std::cout << ammunition << "KOLLA HÄR PRINTAR VI AMMOT" << std::endl;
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
			float pi = 3.14159265358979323846;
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
		v_x = 0;
		v_y = 0;
		x_movement = 0;
		y_movement = 0;
	
		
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

void Projectiles::set_turn(int /*state*/)
{
	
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
    :Projectiles(deg,pow,4,15,30,players)
{

 if (!bomb2_texture.loadFromFile("images/bomb2.png"))
    {
		std::cout << "Fel:" << std::endl;
    }
 if(!explodes_texture.loadFromFile("images/explodes.png"))

	{
		std::cout << "Fel:" << std::endl;
	}
	

    bomb2.setTexture(bomb2_texture);
    bomb2.setScale(0.05,0.05);

	sf::Vector2u size = explodes_texture.getSize();
	explodes.setOrigin(size.x / 2.f, size.y / 2.f);

    explodes.setTexture(explodes_texture);
    explodes.setScale(10,10);

	//bomb2.setOrigin(size.x/2, size.y/2);
	//std::cout << ammunition << "Ammo i Bomb::Bomb" << std::endl;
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
	
	//std::cout << ammunition << "Ammo i Bomb::update" << std::endl;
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
		v_y = -1*v_y *0.6;
		v_x = v_x * 0.8;
		
			
	}
	else if(floor_hit == 2)
	{
		sf::Vector2f positions = bomb2.getPosition();
		bomb2.setPosition(positions.x,positions.y - 40); 
		v_y = -1*v_y *0.6;
		v_x = v_x * 0.8;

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
	 // lade till 
	//Här kan Ludiv lägga in ett står eldmoln !
}

void Bomb::give_bounce(sf::Time dt)
{
	float gravity = 9.82;
	/*
	if( floor_hit== 1 ) 
	{
	// Sätter nya begynelse hastigheter
	v_y = std::sin(30) * 500;
	v_x = std::cos(30) * 500;
	
	}

	if( floor_hit == 2)

	{
		v_y = std::sin(30) * 150;
		v_x = std::cos(30) * 150;

	}
	*/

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
    :Projectiles(deg,pow,2,35,20,players)
{

	if (!missile_texture.loadFromFile("images/missile.png"))
    {
	std::cout << "Fel:" << std::endl;
    }


	missile.setTexture(missile_texture);
    missile.setScale(0.1,0.1);
    //missile.setPosition(20,540);
	//missile.setRotation(90); //Tog bort kolla lite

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
			//sight.setScale(0.1,0.1);
			//sight.setRotation(0.f);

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
		//Projectiles::update(dt); 
		if( state != 2)
		{
			if(state == 0)
			{
				show_ammo();
			}
			Projectiles::update(dt); 
			return;
		}
		//std::cout << direction.x << " Kolla hur snabba domn är wtf" << direction.y << std::endl;
		turned();
		//std::cout << direction.x << " Kolla hur snabba domn är wtf" << direction.y << std::endl;
		float speeds = power * 300;
		missile.move(direction * speeds * dt.asSeconds() );
		
		float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
   		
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

		/*
		if( player == 1)
		{	float haha = 360 -angle;
			if( direction.y > 0)
			{
				
				missile.setRotation(haha); //Funkar
			}
			if( turn == true)
			{
				missile.setRotation(haha + 45);
			}
		}
		else if(player == 2)
		{
			if( turn == false)
			{
			missile.setRotation(180-angle); // FUnkar
			}
			if( turn == true)
			{
				missile.setRotation(angle);

			}
		}
		*/

}


void Missile::turned()
{	
	if( turn == true)
	{	
		//std::cout << "kolla turn blev true och vi står i missile" << std::endl;
		float dive = 2.5f;
		if(player == 1)
		{
			direction.x = dive;
			direction.y = dive;
		} 
		else if( player == 2)
		{
			direction.x = -1*dive;
			direction.y = dive;

		}
		
	}
	turn = false;
}



void Missile::set_turn(int set_state)
{ 
	state = set_state;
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
			missile.setRotation(45);
		}
		if(player == 2)
		{
			missile.setRotation(315);
		}
	}
	shoot_missile();
	Projectiles::spawn_projectile();
}


//////////////////////////////Split-Klassen/////////////////////



Split::Split(float deg, float pow,int players)
    :Projectiles(deg,pow,5,20,15,players), prep_missiles{false}, pressed_R{false}
{

	if (!drone_texture.loadFromFile("images/drone.png"))
    {
		std::cout << "Fel:" << std::endl;
    }

	if (!missile_texture.loadFromFile("images/missile.png"))
    {
		std::cout << "Fel:" << std::endl;
    }
	drone.setTexture(drone_texture);
    drone.setScale(0.5,0.5);
    //drone.setPosition(player_pos.x,player_pos.y);

	sf::Vector2u size_missile = missile_texture.getSize();
	
  	missile_left.setOrigin(size_missile.x/2, size_missile.y / 2);
	missile_center.setOrigin(size_missile.x/2, size_missile.y / 2);
	missile_right.setOrigin(size_missile.x/2, size_missile.y / 2);

	missile_left.setTexture(missile_texture);
	missile_left.setScale(0.05, 0.05);
	
	missile_center.setTexture(missile_texture);
	missile_center.setScale(0.05, 0.05);
	
	missile_right.setTexture(missile_texture);
	missile_right.setScale(0.05, 0.05);
	//drop = false;
}

void Split::render(sf::RenderWindow& window)
{
    window.draw(drone);

    if (pressed_R == true)
    {
		window.draw(missile_left);
        window.draw(missile_center);
        window.draw(missile_right);
		//drop hinner aldrig slå om till true
    }

    Projectiles::render(window);
	//nya render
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
		missile_left_velocity.x = std::cos(120);
		missile_left_velocity.y = std::sin(120);

		missile_center_velocity.x = std::cos(90);
		missile_center_velocity.y = std::sin(90);

		missile_right_velocity.x = std::cos(60);
		missile_right_velocity.y = std::sin(60);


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
			missile_left.move(cos(90)*missile_left_velocity.x *1, sin(90)*missile_left_velocity.y * 1);
			missile_center.move(cos(90)*missile_center_velocity.x *1, sin(90)*missile_center_velocity.y *1);
			missile_right.move(cos(90)*missile_right_velocity.x *1, sin(90)*missile_right_velocity.y *1);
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
    // låt INTE Projectiles styra efter att drönaren är skjuten
    Projectiles::update(dt);
	drop_missiles();

    // Drönaren flyger tills missiler släpps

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
		missile_left.setPosition(10000,10000);
	}
	else if(index == 1)
	{
		missile_center.setPosition(10000,10000);
	}
	else if (index == 2)
	{
		missile_right.setPosition(10000,10000);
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
	/*
	missile_left.setPosition(drone.getPosition());
	missile_center.setPosition(drone.getPosition());
	missile_right.setPosition(drone.getPosition());
	*/
	

	Projectiles::spawn_projectile();


}


//////////////////////////////Default_Weapon-Klassen/////////////////////

Default_Weapon::Default_Weapon(float deg, float pow, int players)
    :Projectiles(deg,pow,10000000,10,15,players)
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
		//sight.setScale(1,1);
		//sight.setRotation(0.f);
		kofot.setRotation(0.f);
	 }
	Projectiles::handle(event);
}




void Default_Weapon::update(sf::Time dt)
{	Projectiles::update(dt); 

	if ( fired == true )
	{
		kofot.rotate(0.05);
	}

	if( player == 1)
	{
		kofot.move(x_movement*5,y_movement*5);
	}
	if ( player == 2)
	{
		kofot.move(-x_movement*5,-y_movement*5);		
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


/////////////////////////////////////////////////////////////////////////////////////////////



/*
int main()
{

    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");

	
    //Projectiles p(360.f, 0.1f, 5, 10.f, 5.f);
	//Bomb p(360.f, 0.1f);
	//Default_Weapon p(360.f, 0.1f);
	//Missile p(360.f, 0.1f);
	Split p(360.f, 0.1f);

	sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
		sf::Time dt{clock.restart()};
				
				
        while (window.pollEvent(event))
        {
	
	
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            p.handle(event);
		
        }
	
	
		p.update(dt);
        window.clear(sf::Color::White);
        p.render(window);
        window.display();
		
		
   q          
    }
		
}

*/

