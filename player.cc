#include "player.h"
#include <iostream>
#include "Projectiles.h"

using namespace std;

Player::Player(float pos_x,float pos_y,int id)
    :GameObjects{}, velocityX{100.f}, velocityY{0.f}, activeProjectile{}, projectiles{}, 
    health{100}, texture{}, player_id{id}, active_turn{-1}, stamina{100.f}, 
    
    onGround{false}, proj_index{}
, health_texture{}, health_sprite{}, proj_index{}

{
    if(player_id == 1)
    {
        if (!texture.loadFromFile("player_sprite.png"))
        {
        throw runtime_error("Kunde inte ladda textur");
        }
    }
    else if(player_id == 2)
    {
        if (!texture.loadFromFile("builder_sprite.png"))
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
    
    
    position.x = pos_x;
    position.y = pos_y;

    sprite.setPosition(position.x, position.y);

    hitbox = sprite.getGlobalBounds();

    GameObjects* test_bomb{new Bomb(360.f, 0.1f)};
    GameObjects* test_kofot{new Defualt_Weapon(360.f, 0.1f)};
    projectiles.push_back(test_bomb);
    projectiles.push_back(test_kofot);
    projectiles.push_back(test_kofot);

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

    health_sprite.setTexture(health_texture);
    sf::Vector2u sizeH = health_texture.getSize();
    health_sprite.setOrigin(sizeH.x / 2.f, sizeH.y);
    

    if (!health_texture.loadFromFile("images/heart_sprite01.png"))
    {
        throw runtime_error("Kunde inte ladda textur (health)");
    }

    health_sprite.setTexture(health_texture);
    sf::Vector2u sizeH = health_texture.getSize();
    health_sprite.setOrigin(sizeH.x / 2.f, sizeH.y);
    

}

sf::Vector2f Player::get_position() const
{
    return sprite.getPosition();
}

void Player::set_position(const sf::Vector2f& new_pos)
{
    sf::Vector2f new_x {get_position()};
    sprite.setPosition(new_x.x , new_pos.y);
    velocityY = 0.f;
    onGround = true;
}

void Player::health_pos()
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

void Player::updateHealthTexture()
{
    if((health > 60) and (health <= 80))
    {
        if (!health_texture.loadFromFile("images/heart_sprite02.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 40)
    {
        if (!health_texture.loadFromFile("images/heart_sprite03.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 20)
    {
        if (!health_texture.loadFromFile("images/heart_sprite04.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 0)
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
    }

    health_sprite.setTexture(health_texture);
}

void Player::health_pos()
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

void Player::updateHealthTexture()
{
    if((health > 60) and (health <= 80))
    {
        if (!health_texture.loadFromFile("images/heart_sprite02.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 40)
    {
        if (!health_texture.loadFromFile("images/heart_sprite03.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 20)
    {
        if (!health_texture.loadFromFile("images/heart_sprite04.png"))
        {
        throw runtime_error("Kunde inte ladda textur (health)");
        }
    }
    else if(health > 0)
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
    }

    health_sprite.setTexture(health_texture);
}

void Player::swap_projectile()
{
    return;
}

void Player::shoot() const
{
    return;
}

void Player::move(sf::Vector2f /*direction*/)
{
    return;
}

void Player::takeDamage(int amount)
{
    health -= amount;
    updateHealthTexture();

}

void Player::handle(const sf::Event& event)
{
    //if (active_turn == 1 or active_turn == 2 ) //ändrat
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Q)
        {
            next_proj();
        }
    }
    
    if (active_turn != -1)
    {
        /*
        for (GameObjects* proj : projectiles) //tar in alla spel objekt, och uppdaterar
        if(active_turn == 0)
        {
            proj->set_turn(-1);
        }
        else
        {
            proj->handle(event); 
        }
        */
        if(active_turn == 0)
        {
            projectiles[proj_index] -> set_turn(-1);
        }
        else
        {
            projectiles[proj_index] -> handle(event);
        }
    }
    
    return;
}

void Player::update(sf::Time dt)
{
    const float gravity = 981.f;
    float speed {dt.asSeconds() * velocityX};

    if (active_turn != -1) //ändrat
    {
        if(stamina > 0)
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
        else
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

        ///////Nedåt mot Projektil///

        projectiles[proj_index] ->update(dt);
    }

    if(!onGround)
    {
        velocityY += gravity * dt.asSeconds();
        sprite.move(0, velocityY * dt.asSeconds()); 
    }

    health_pos();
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
    velocityY = 0.f;
    stamina = 100.f;
    return ;
}

int Player::return_state()
{
    return active_turn;
}


sf::FloatRect Player::bounds() const
{
    return sprite.getGlobalBounds();
}

void Player::next_proj()
{
    int curr_state {projectiles[proj_index]->return_state()};
    if (curr_state == 0)
    {
        proj_index = (proj_index +1) % projectiles.size();
        projectiles[proj_index] -> set_turn(curr_state);
    }
}
