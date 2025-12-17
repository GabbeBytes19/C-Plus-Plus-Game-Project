#include "player.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include "Projectiles.h"

using namespace std;

Player::Player(float pos_x,float pos_y,int id, string& input_name)
    :GameObjects{}, velocityX{}, velocityY{0.f}, activeProjectile{}, projectiles{}, 
    health{}, texture{}, player_id{id}, active_turn{-1}, stamina{}, onGround{false},
    health_texture{}, health_sprite{},proj_index{}, name{input_name}, original_stam{}
{
    ifstream file{"player.txt"};
    string rad{};
    string name{};
    string value{};

    if (!file) 
    {
        throw logic_error("Kunde inte öppna filen för players värde");
    }

    while(getline(file, rad))
    {
        stringstream ss{rad};
        ss >> name >> value;
        if (name == "velocityX") velocityX = std::stof(value);
        else if (name == "health") health = std::stoi(value);
        else if (name == "stamina") stamina = std::stof(value);
    }

    original_stam = stamina;
    
    load_sprites();

    position.x = pos_x;
    position.y = pos_y;

    sprite.setPosition(position.x, position.y);

    load_projectiles();

    load_health();
}

Player::~Player()
{
    for (auto* proj : projectiles)
        delete proj;

    projectiles.clear();
}

void Player::load_sprites()
{
        if(player_id == 1)
    {
        if (!texture.loadFromFile("images/player_sprite.png"))
        {
        throw runtime_error("Kunde inte ladda textur");
        }
    }
    else if(player_id == 2)
    {
        if (!texture.loadFromFile("images/builder_sprite.png"))
        {
            throw runtime_error("Kunde inte ladda textur");
        }
    }
    else
    {
        throw logic_error("Spelar_ID existerar ej, välj 1 eller 2");
    }
    

    sprite.setTexture(texture);
    sf::Vector2u size = texture.getSize();
    sprite.setOrigin(size.x / 2.f, size.y);
    if(player_id == 1)
    {
        sprite.setScale(2.f,2.f);
    }
    else
    {
        sprite.setScale(-2.f,2.f); 
    }
}

void Player::load_projectiles() 
{
    GameObjects* test_bomb{new Bomb(360.f, 0.1f,player_id)};
    GameObjects* test_kofot{new Default_Weapon(360.f, 0.1f,player_id)};
    GameObjects* test_missil{new Missile(360.f, 0.1f,player_id)};
    GameObjects* test_split{new Split(360.f, 0.1f,player_id)};

    projectiles.push_back(test_bomb);
    projectiles.push_back(test_kofot);
    projectiles.push_back(test_missil);
    projectiles.push_back(test_split);
}

void Player::load_health() 
{
    if (!health_texture.loadFromFile("images/heart_sprite01.png"))
    {
        throw runtime_error("Kunde inte ladda textur (health)");
    }

    health_sprite.setTexture(health_texture);
    sf::Vector2u sizeH = health_texture.getSize();
    health_sprite.setOrigin(sizeH.x / 2.f, sizeH.y);
    

    if (!health_texture.loadFromFile("images/heart_sprite01.png"))
    {
        throw runtime_error("Kunde inte ladda textur (health)");
    }
}

sf::Vector2f Player::get_position() const
{
    return sprite.getPosition();
}

void Player::set_position(const sf::Vector2f& new_pos)
{
    sf::Vector2f new_x {get_position()};
    sprite.setPosition(new_pos.x , new_pos.y);
    velocityY = 0.f;
    onGround = true;
}

void Player::health_pos() //Håller healthbaren över karaktärens huvud
{
    sf::Vector2f player_pos{get_position()};
    sf::FloatRect bounds = sprite.getGlobalBounds();
    float barX = player_pos.x;
    float barY = bounds.top - 10;

    if(player_id == 1)
    {
        health_sprite.setPosition(barX, barY -10);
    }
    else if(player_id == 2)
    {
        health_sprite.setPosition(barX+4, barY -10);
    }
}

void Player::updateHealthTexture() //Ändrar spriten på hjärtat när karaktären tagit tillräckligt med damage
{
    if((health > 60) and (health <= 80))
    {
        if (!health_texture.loadFromFile("images/heart_sprite02.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health <= 60 and health > 40)
    {
        if (!health_texture.loadFromFile("images/heart_sprite03.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health <= 40 and health > 20)
    {
        if (!health_texture.loadFromFile("images/heart_sprite04.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health <= 20 and health > 0)
    {
        if (!health_texture.loadFromFile("images/heart_sprite05.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");

        }
    }
    else if(health <= 0)
    {
        if (!health_texture.loadFromFile("images/heart_sprite06.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }

        health = 0;
    }

    health_sprite.setTexture(health_texture);
}

void Player::takeDamage(int amount)
{
    health -= amount;
    updateHealthTexture();

}

void Player::handle(const sf::Event& event) //Byta vapen på Q, skickar ner handle till projektilen
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Q)
        {
            next_proj();
        }
    }
    
    if (active_turn != -1)
    {
        projectiles[proj_index] -> handle(event);

    }
    
    
    return;
}

void Player::update(sf::Time dt)
{
    const float gravity = 981.f;
    float speed {dt.asSeconds() * velocityX};
    
    if (active_turn != -1) //ändrat
    {
        if(stamina > 0) //Kan röra på sig så länge den har stamina
        {
            if(player_id == 1 and active_turn == 0)
            {
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                {
                    sprite.setScale(2.f,2.f);
                    sprite.move(speed, 0);
                    stamina -= speed;
                }
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                {
                    sprite.setScale(-2.f,2.f);
                    sprite.move(-speed, 0);
                    stamina -= speed;
                }
            }
            else if(player_id == 2 and active_turn == 0)
            {
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
                {
                    sprite.setScale(2.f,2.f);
                    sprite.move(speed, 0);
                    stamina -= speed;
                }
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                {
                    sprite.setScale(-2.f,2.f);
                    sprite.move(-speed, 0);
                    stamina -= speed;
                } 
            }
        }
        else //Vänder karaktären till mitten när man får slut på stamina
        {
            if(player_id == 1)
            {
                sprite.setScale(2.f,2.f);
            }
            else if(player_id == 2)
            {
                sprite.setScale(-2.f,2.f);
            }
        } 

        //Kör update på projektilen och skickar med sin position till projektilen
        auto* proj = static_cast<Projectiles*>(projectiles[proj_index]);
        sf::Vector2f curr_pos = get_position();
        proj -> fetch_player_pos(curr_pos);
        projectiles[proj_index] ->update(dt);
    }
    if(active_turn == 1) //Vänder karaktären mot mitten när man börjar skjuta
    {
        if(player_id == 1)
        {
            sprite.setScale(2.f,2.f);
        }
        else if(player_id == 2)
        {
            sprite.setScale(-2.f,2.f);
        }
    }

    if(!onGround) //Gravitation
    {
        velocityY += gravity * dt.asSeconds();
        sprite.move(0, velocityY * dt.asSeconds()); 
    }

    health_pos();
    onGround = false;
    return;
}

void Player::render(sf::RenderWindow& window)
{
    window.draw(health_sprite);
    window.draw(sprite);
    if (active_turn != -1 and active_turn != 0) //körs för alla värden utom -1 & 0
    {
        projectiles[proj_index] -> render(window);
    }
    return;
}

void Player::set_turn(int state) //ändrat från bool
{
    active_turn = state;
    if (onGround)
    {
        velocityY = 0.f;
    }
    if (active_turn == -1)
    {
        projectiles[proj_index] -> set_turn(active_turn);
    }

    stamina = original_stam;
}

int Player::return_state()
{
    return active_turn;
}

int Player::return_health() const
{
    return health;
}

std::string Player::return_player_name() const
{
    return name;
}

int Player::return_player_id() const
{
    return player_id;
}


sf::FloatRect Player::bounds() const
{
    return sprite.getGlobalBounds();
}

void Player::next_proj() //Byter till nästa projektil i listan
{
    int curr_state {projectiles[proj_index]->return_state()};
    if (curr_state == 0)
    {
        proj_index = (proj_index +1) % projectiles.size(); 
        projectiles[proj_index] -> set_turn(curr_state);
        auto* proj = static_cast<Projectiles*>(projectiles[proj_index]);
        proj->fetch_player_pos(get_position());
        proj->spawn_projectile();
    }
}

void Player::set_proj_state(int input_state) const
{
    projectiles[proj_index] -> set_turn(input_state);
}

GameObjects* const& Player::return_active_proj() const
{
    return projectiles[proj_index];
}
