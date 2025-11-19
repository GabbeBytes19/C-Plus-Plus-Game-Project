#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <ostream>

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
        ////////////7

        sf::Texture texture_sight;
        if (!texture_sight.loadFromFile("black_sight.png"))
        {
        std::cout << "Fel:" << std::endl;
        }
        sf::Sprite sight;
        sight.setTexture(texture_sight);
        sight.setScale(1000,1000);

        ////////////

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
        window.clear();
        window.draw(sprite_shroom);
        window.draw(sight);
        window.display();

    }
    return 0;
}
/*
    sf::Texture texture;
    if (!texture.loadFromFile("black_sight.png"))
    {
	std::cout << "Fel:" << std::endl;
    }
    sf::Sprite sight;
    sight.setTexture(texture);
    sight.setScale(1000,1000);
    
    sf::RenderWindow window(sf::VideoMode(800, 600), "My window");
    while ( window.isOpen() )
    {
	sf::Event event;
        while ( window.pollEvent(event) )
        {
            if (event.type == sf::Event::Closed )
	    {
                window.close();
	    }
        }
 
	window.clear(sf::Color::White);
	window.draw(sight);
	window.display();
*/
