#include "State.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "gameobjects.h"
#include "player.h"
#include "terrain.h"
#include <vector>
#include <iostream>
#include "Projectiles.h"

using namespace std;
////////////////////////////

State::State(const sf::Vector2u & windowSize, Settings& settings)
    :windowSize{windowSize}, settings{settings}, highscore_list{}
    //state_stack{}
{
};

State::~State()
{};

void State::init_game()
{
    State* play_state = new GameState(windowSize, settings) ; 
    state_stack.push(play_state);
}

void State::pause_game()
{
    State* pause_state = new PauseState(windowSize, settings);
    state_stack.push(pause_state);
}

void State:: go_menu()
{
    State* menu_state = new MenuState(windowSize, settings);
    state_stack.push(menu_state);
}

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
    State* active_state = state_stack.top();
    if (event.type == sf::Event::KeyPressed)
    {
        if( (active_state -> find_id()) == "Game")
        {
            if (event.key.code == sf::Keyboard::Escape)
                {
                pause_game();
                }
        }
    
        if((active_state -> find_id()) == "Pause")
        {
            if(event.key.code == sf::Keyboard::Space)
            {
                int idx = active_state -> get_selected_index();
                if(idx == 0)
                {
                    state_stack.pop();
                }
                else if(idx == 1)
                {
                    ;
                }
                else if(idx == 2)
                {
                    ;
                }
                else if(idx == 3)
                {
                    go_menu();
                }
            }
        }
        if((active_state -> find_id()) == "Menu")
        {
            if(event.key.code == sf::Keyboard::Space)
            {
                int idx = active_state -> get_selected_index();
                if(idx == 0)
                {
                    init_game();
                }
                else if(idx ==1)
                {
                    ;
                }
                else if(idx == 2)
                {
                    ;
                }
                else if(idx == 3)
                {
                    request_quit();
                }
            }
        }
    }
    state_stack.top() -> handle(event);
    return;
}


std::string State::find_id()
{
    return "";
}

void State::request_quit()
{
    quit_requested = true;
}

bool State::wants_quit()
{
    return quit_requested;
}

////////////////////
PauseState::PauseState(const sf::Vector2u& windowSize, Settings& settings)
    :State(windowSize, settings), texture{}, my_id{"Pause"}
{
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    vector<string> labels{ "Resume", "Highscore", "Settings", "Go to Menu"};
    options.clear();
    float y_step = 60.f;
    float totalHeight = y_step * static_cast<float>(labels.size());
    float start_y = (static_cast<float>(windowSize.y) - totalHeight) / 2.f;
    float center_x = static_cast<float>(windowSize.x) / 2.f;

    for(size_t i = 0; i < labels.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(labels[i]);
        text.setCharacterSize(32);
        text.setFillColor(sf::Color::Black);
        
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(
            bounds.left + bounds.width / 2.f,
            bounds.top + bounds.height / 2.f);
        text.setPosition(
            center_x, start_y + static_cast<float>(i)*y_step);
        options.push_back(text);
    }
    selected_index = 0;
};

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

void PauseState::render(sf::RenderWindow& window)
{
    for (std::size_t i = 0; i < options.size(); ++i)
    {
        if(static_cast<int>(i) == selected_index)
        {
            options[i].setFillColor(sf::Color::Red);
        }
        else
        {
            options[i].setFillColor(sf::Color::Black);
        }
        window.draw(options[i]);
    }
    return;
}

void PauseState::handle(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Up)
        {
            selected_index--;
            if (selected_index < 0)
                selected_index = static_cast<int>(options.size()) - 1;
        }
        else if (event.key.code == sf::Keyboard::Down)
        {
            selected_index++;
            if (selected_index >= static_cast<int>(options.size()))
                selected_index = 0;
        }
    }
    return;
}

string PauseState::find_id() 
{
    return my_id;
}

int PauseState::get_selected_index()
{
    return selected_index;
}

//////////////////////////////
MenuState::MenuState(const sf::Vector2u& windowSize, Settings& settings)
    :State(windowSize, settings), texture{}, my_id{"Menu"}
{
    /*if(!texture.loadFromFile("menu.jpeg"))
    {
        throw runtime_error("Kunde inte ladda textur");
    }
    sprite.setTexture(texture);
    sprite.setPosition(100.f, 200.f);
    */
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    vector<string> labels{ "New game", "Highscore", "Settings", "Quit"};
    options.clear();
    float y_step = 60.f;
    float totalHeight = y_step * static_cast<float>(labels.size());
    float start_y = (static_cast<float>(windowSize.y) - totalHeight) / 2.f;
    float center_x = static_cast<float>(windowSize.x) / 2.f;

    for(size_t i = 0; i < labels.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(labels[i]);
        text.setCharacterSize(32);
        text.setFillColor(sf::Color::Black);

        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(
            bounds.left + bounds.width / 2.f,
            bounds.top + bounds.height / 2.f);
        text.setPosition(
            center_x, start_y + static_cast<float>(i)*y_step);
        options.push_back(text);
    }
    selected_index = 0;
};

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

void MenuState::render(sf::RenderWindow& window)
{
    for (std::size_t i = 0; i < options.size(); ++i)
    {
        if(static_cast<int>(i) == selected_index)
        {

            options[i].setFillColor(sf::Color::Red);
        }
        else
        {
            options[i].setFillColor(sf::Color::Black);
        }
        window.draw(options[i]);
    }
    return;
}

void MenuState::handle(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Up)
        {
            selected_index--;
            if (selected_index < 0)
                selected_index = static_cast<int>(options.size()) - 1;
        }
        else if (event.key.code == sf::Keyboard::Down)
        {
            selected_index++;
            if (selected_index >= static_cast<int>(options.size()))
                selected_index = 0;
        }
    }
    return;
}

void MenuState::showhighscore()
{
    return;
}

string MenuState::find_id() 
{
    return my_id;
}

int MenuState::get_selected_index()
{
    return selected_index;
}
/////////////////////////////
GameState::GameState(const sf::Vector2u& windowSize, Settings& settings)
    :State(windowSize, settings), object{} , my_id{"Game"}, proj_collision{false}
{
    GameObjects* player_1{new Player(100.0f, 100.0f, 1, name1)};
    GameObjects* player_2{new Player(700.0f, 100.0f, 2, name2)};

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
    //players[player_index] -> set_turn(true); //player 1 startar
    players[player_index] -> set_turn(0); //player 1 startar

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
    sf::Vector2f old_position {(players[1] -> get_position())};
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
        for (auto& obj2 : object )
        {
            if (obj1 == obj2)
            {
                continue; 
            }
            if(auto player = dynamic_cast<Player*>(obj1))
            {
                if(auto terrain = dynamic_cast<Terrain*>(obj2))
                {
                    if ( player -> collides(terrain) )
                    {
                        float terrainTop = terrain->get_position().y;
                        player -> set_position(sf::Vector2f {player->get_position().x, terrainTop});
                    }
                }
                GameObjects* act_proj{player -> return_active_proj()};
                if (!proj_collision)
                {
                    if (auto other_player = dynamic_cast<Player*>(obj2))
                    {
                        if (act_proj -> collides(other_player))
                        {
                            other_player->takeDamage(20);
                            std::cout << "heeej"<<std::endl;
                            proj_collision = true;
                            //next_turn();
                            break;
                        }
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
    int curr_state{players[player_index] -> return_state()}; //hämtar player state 
    if (curr_state == 3)
    {
        players[player_index] -> set_turn(-1); //va false
        player_index = (player_index + 1) % players.size();
        players[player_index] -> set_turn(0); //va true
        proj_collision = false;
    }
    else
    {
        players[player_index] -> set_turn(curr_state + 1);
    }

    return;
}

string GameState::find_id()
{
    return my_id;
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

