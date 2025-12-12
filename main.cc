#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <ostream>
#include "State.h"
#include "gameobjects.h"
#include "player.h"
#include "settings.h"
#include <vector>
/*
int main()
{
    sf::RenderWindow window(sf::VideoMode(800,600), "exempel");

    while (window.isOpen())
    {
        sf::Event event; //T.ex. tangetinput 
        sf::Texture texture_shroom;

        if (!texture_shroom.loadFromFile("pngegg.png"))
        {
            return -1;
        }
        ////////////Från Projectil

        sf::Texture texture_sight;
        if (!texture_sight.loadFromFile("black_sight.png"))
        {
        std::cout << "Fel:" << std::endl;
        }
        sf::Sprite sight;
        sight.setTexture(texture_sight);
        sight.setScale(0.1, 0.1);
        

        /////////////////

        sf::Sprite sprite_shroom; //Objektrepresation, bild i detta fall
        sprite_shroom.setTexture(texture_shroom); //sätter denna sprite till får svamp

        //Centrerar bilden i mitten av fönstret
        sf::Vector2u size = texture_shroom.getSize(); //2-D vektor som vi tar in storleken på bilden
        sprite_shroom.setOrigin(size.x / 2.f, size.y / 2.f); //sätter origo i mitten på bilden
        sprite_shroom.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f); //sätter
        //objektets origo i vald position på window (centrum)

        while (window.pollEvent(event)) //kö med händelser i fönstret
        {
            if (event.type == sf::Event::Closed) 
            {
                window.close();
            }
        }
        window.clear(sf::Color::White);
        window.draw(sprite_shroom);
        window.draw(sight);
        window.display();

    }
    return 0;
}

*/
int main()
{
    sf::RenderWindow window(sf::VideoMode(1960,1080), "exempel");
    SoundManager soundManager;
    Settings settings(soundManager);
    State test_state{window.getSize(), settings};
    test_state.go_menu();
    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
        sf::Time dt{clock.restart()};

        while (window.pollEvent(event)) //kö med händelser i fönstret
        {
            if (event.type == sf::Event::Closed) 
            {
                window.close();
            }
            test_state.handle(window, event);
            if(test_state.wants_quit())
            {
                window.close();
            }
        }

        test_state.update(dt);
        window.clear(sf::Color::White);
        test_state.render(window);
        window.display();
    }
    return 0;
}
