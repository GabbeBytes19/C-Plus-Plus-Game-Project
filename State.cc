#include "State.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "gameobjects.h"
#include "player.h"
#include "terrain.h"
#include <vector>
#include <iostream>

////////////////////////////

State::State()
    :highscore_list{}
    //state_stack{}
{
};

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

void State::update(sf::Time dt)
{
    //std::cout << state_stack.size() << std::endl;
    state_stack.top() -> update(dt);
    return;
}

void State::render(sf::RenderWindow& window)
{
    state_stack.top() -> render(window);
    return;
}

void State::handle(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            std::cout << "hoppa main menu" << std::endl;
            
        }
    }
    state_stack.top() -> handle(event);
    return;
}

void State::init_game()
{
    State* play_state = new GameState() ; 
    state_stack.push(play_state);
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
    :object{}  
{
    GameObjects* player_1{new Player(100.0f, 100.0f, 1)};
    GameObjects* player_2{new Player(700.0f, 100.0f, 2)};

    sf::Vector2f size{800.f,1.f};
    sf::Vector2f pos{0, 500};
    GameObjects* ground{new Terrain(size, pos)};
    object.push_back(ground);
    //object.push_back(player_1);
    //object.push_back(player_2);
    players.push_back(player_1);
    players.push_back(player_2);
    object.push_back(player_1);
    object.push_back(player_2);
    players[player_index] -> set_turn(true); //player 1 startar


};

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

void GameState::update(sf::Time dt)
{
    if (goPause)
    {
        std::cout << "Lösningar för att komma till menu" << std::endl;
    }

    for (GameObjects* obj : object) //tar in alla spel objekt, och uppdaterar
    {
        obj->update(dt); 
    }

    for (auto& obj1 : object)
    {
        if(auto player = dynamic_cast<Player*>(obj1))
        {
            for (auto& obj2 : object)
            {
                if(auto terrain = dynamic_cast<Terrain*>(obj2))
                {
                    if ( player -> collides(terrain) )
                    {
                        float terrainTop = terrain->get_position().y;
                        player -> set_position(sf::Vector2f {player->get_position().x, terrainTop});
                    }
                }
            }
        }
       
    }
    
    return;
}

void GameState::render(sf::RenderWindow& window)
{     
    for (GameObjects* obj : object) //tar in alla spel objekt, och uppdaterar window
    {
        obj->render(window); 
    }
    return;
}

void GameState::handle(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            //goPause = true;
        }
        
        if (event.key.code == sf::Keyboard::Space)
        {
            next_turn();
            //Vi byter tur genom space
        }
            
    }
    //object[player_index] -> handle(event);
    
    for (GameObjects* obj : object) //tar in alla spel objekt, och skickar med input
    {
        obj->handle(event); 
    }
        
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

void GameState::next_turn()
{
    players[player_index] -> set_turn(false);
    player_index = (player_index + 1) % players.size();
    players[player_index] -> set_turn(true);

    return;
}



/*
int main()
{
    sf::RenderWindow window(sf::VideoMode(800,600), "exempel");
    GameState s2{};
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
            s2.handle(event);
        }

        s2.update(dt);
        window.clear();
        s2.render(window);
        window.display();
    }
    return 0;
}

*/

