#include "State.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

////////////////////////////
State::State()
    :state_stack{},highscore_list{}
{};

State::~State()
{};

void State::changeState()
{
    return;
}

void State::popState()
{
    return;
}

void State::pushState()
{
    return;
}

void State::clear()
{
    return;
}

void State::update(sf::Time /*dt*/)
{
    return;
}

void State::render(sf::RenderWindow& /*window*/)
{
    
    return;
}

void State::handle(const sf::Event& /*event*/)
{
    return;
}

////////////////////
PauseState::PauseState()
{};

void PauseState::changeState()
{
    return;
}

void PauseState::popState()
{
    return;
}

void PauseState::pushState()
{
    return;
}

void PauseState::update(sf::Time /*dt*/)
{
    return;
}

void PauseState::render(sf::RenderWindow& /*window*/)
{
    return;
}

void PauseState::handle(const sf::Event& /*event*/)
{
    return;
}

//////////////////////////////
MenuState::MenuState()
{};

void MenuState::changeState()
{
    return;
}

void MenuState::popState()
{
    return;
}

void MenuState::pushState()
{
    return;
}

void MenuState::update(sf::Time /*dt*/)
{
    return;
}

void MenuState::render(sf::RenderWindow& /*window*/)
{
    return;
}

void MenuState::handle(const sf::Event& /*event*/)
{
    return;
}

void MenuState::showhighscore()
{
    return;
}
/////////////////////////////
GameState::GameState()
    //:object{}  
{};

void GameState::changeState()
{
    return;
}

void GameState::popState()
{
    return;
}

void GameState::pushState()
{
    return;
}

void GameState::update(sf::Time /*dt*/)
{
    return;
}

void GameState::render(sf::RenderWindow& /*window*/)
{
    return;
}

void GameState::handle(const sf::Event& /*event*/)
{
    return;
}

void GameState::gameover()
{
    return;
}

void GameState::save_score()
{
    return;
}

void GameState::generate_map()
{
    return;
}

void GameState::collision()
{
    return;
}

///////
//flyttat till main funktion
/*
int main()
{
    sf::RenderWindow window(sf::VideoMode(800,600), "exempel");

    while (window.isOpen())
    {
        sf::Event event; //T.ex. tangetinput 
        sf::Texture texture;

        if (!texture.loadFromFile("pngegg.png"))
        {
            return -1;
        }

        sf::Sprite sprite; //Objektrepresation, bild i detta fall
        sprite.setTexture(texture); //sätter denna sprite till får svamp

        //Centrerar bilden i mitten av fönstret
        sf::Vector2u size = texture.getSize(); //2-D vektor som vi tar in storleken på bilden
        sprite.setOrigin(size.x / 2.f, size.y / 2.f); //sätter origo i mitten på bilden
        sprite.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f); //sätter
        //objektets origo i vald position på window (centrum)

        while (window.pollEvent(event)) //kö med händelser i fönstret
        {
            if (event.type == sf::Event::Closed) 
            {
                window.close();
            }
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
    return 0;
}

*/


