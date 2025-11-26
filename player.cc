#include "player.h"
#include <iostream>
#include "Projectiles.h"

using namespace std;

Player::Player(float pos_x,float pos_y,int id)
    :GameObjects{}, velocityX{100.f}, velocityY{0.f}, activeProjectile{}, projectiles{}, 
    health{100}, texture{}, player_id{id}, active_turn{false}, stamina{100.f}, groundY{500.f}, onGround{false}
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

    ////// Hugo TEST////
    /*
    GameObjects* proj_1{new Projectiles(360.f, 0.1f, 5, 10.f, 5.f)}; //skapa projektil
    //GameObjects* proj_1{new Bomb(360.f, 0.1f, 5, 10.f, 5.f)}; 
    projectiles.push_back(proj_1); //lägg den i lista
*/
    
}

sf::Vector2f Player::get_position() const
{
    return sprite.getPosition();
}

void Player::set_position(const sf::Vector2f& new_pos)
{
    sf::Vector2f new_x {get_position()};
    sprite.setPosition(new_x.x , new_pos.y);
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

void Player::takeDamage(int /*amount*/)
{
    return;
}

void Player::handle(const sf::Event& event)
{
    
    for (GameObjects* proj : projectiles) //tar in alla spel objekt, och uppdaterar
    {
        proj->handle(event); 
    }
    
    return;
}

void Player::update(sf::Time dt)
{
    const float gravity = 981.f;
    float speed {dt.asSeconds() * velocityX};

    if (active_turn)
    {
        if(stamina > 0)
        {
            if(player_id == 1)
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
            else if(player_id == 2)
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
    }


    velocityY += gravity * dt.asSeconds();
    sprite.move(0, velocityY * dt.asSeconds());
    
    ///////Nedåt mot Projektil///
    for (GameObjects* proj : projectiles) //tar in alla spel objekt, och uppdaterar
    {
        proj->update(dt); 
    }

    return;
}

void Player::render(sf::RenderWindow& window)
{
    window.draw(sprite);
    for (GameObjects* proj : projectiles) //tar in alla spel objekt, och uppdaterar
    {
        proj->render(window); 
    }
    return;
}

void Player::set_turn(bool state)
{
    active_turn = state;
    velocityY = 0.f;
    stamina = 100.f;
    return ;
}

sf::FloatRect Player::bounds() const
{
    return sprite.getGlobalBounds();
}

/*int main()
{
    sf::RenderWindow window(sf::VideoMode(1500,1000), "exempel");
    sf::Clock clock;

    Player p{100.f,600.f,2};

    while (window.isOpen())
    {
        sf::Event event; //T.ex. tangetinput 

        sf::Time delta{clock.restart()};   

        while (window.pollEvent(event)) //kö med händelser i fönstret
        {
            if (event.type == sf::Event::Closed) 
            {
                window.close();
            }
        }
        p.update(delta);
        window.clear(sf::Color::White);
        p.render(window);
        window.display();
    }
    return 0;
}*/
