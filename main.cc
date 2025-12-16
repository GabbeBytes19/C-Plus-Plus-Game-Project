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
