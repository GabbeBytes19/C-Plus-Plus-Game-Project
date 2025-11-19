#include "player.h"
#include <iostream>

using namespace std;

Player::Player(float pos_x, float pos_y)
    :GameObjects{}, velocity{}, activeProjectile{}, projectiles{}, health{}, texture{}
{
    velocity = 100.f;

    health = 100;

    if (!texture.loadFromFile("pngegg.png"))
    {
        throw runtime_error("Kunde inte ladda textur");
    }

    sprite.setTexture(texture);
    sf::Vector2u size = texture.getSize();
    sprite.setOrigin(size.x / 2.f, size.y / 2.f);

    position.x = pos_x;
    position.y = pos_y;

    sprite.setPosition(position.x, position.y);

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

void Player::handle(const sf::Event& /*event*/)
{
    return;
}

void Player::update(sf::Time dt)
{
    float speed {dt.asSeconds() * velocity};
    
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        sprite.setScale(1.f,1.f);
        sprite.move(speed, 0);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        sprite.setScale(-1.f,1.f);
        sprite.move(-speed, 0);
    }
    return;
}

void Player::render(sf::RenderWindow& window)
{
    window.draw(sprite);
    return;
}

/*int main()
{
    sf::RenderWindow window(sf::VideoMode(1500,1000), "exempel");
    sf::Clock clock;

    Player p{100.f,600.f};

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
        window.clear();
        p.render(window);
        window.display();
    }
    return 0;
}*/
