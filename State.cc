#include "State.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "gameobjects.h"
#include "player.h"
#include "terrain.h"
#include "settings.h"
#include "settings.h"
#include <vector>
#include <iostream>
#include "Projectiles.h"



using namespace std;
////////////////////////////
State::State(const sf::Vector2u & windowSize, Settings& settings)
    :match_won{}, windowSize{windowSize},settings{settings}, highscore_list{}
    //state_stack{}
{
    load_data_from_files("highscores.txt");
    sort_data();
};

State::~State()
{
    while(!state_stack.empty())
    {
        state_stack.pop();
    }
};

void State::init_game()
{
    SoundManager& sm = settings.getSoundManager();
    sm.addTrack("game_music", "images/music.wav");
    sm.playTrack("game_music", true);
    State* play_state = new GameState(windowSize, settings) ; 
    state_stack.push(play_state);
    match_won = false;

    //Ändra win-bool här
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
    check_win_cond();
    State* active = state_stack.top();
    string id = active -> find_id();
    if (auto act_state= dynamic_cast<GameState*>(active))
    {
        if (act_state -> return_active_game())
        {
            if(!gameMusicPlaying)
            {
                std::cout << "Startar musik";
                settings.getSoundManager().playTrack("game_music", true);
                gameMusicPlaying = true;
            }

        }
    //if (id == "Game" && active -> return_active_game())

    }
    else
    {
        if(gameMusicPlaying)
        {
            std::cout << "Stoppar musik";
            settings.getSoundManager().stop();
            gameMusicPlaying = false;
        }
    }
    active -> update(dt);
}

void State::render(sf::RenderWindow& window)
{
    state_stack.top() -> render(window);
    return;
}

void State::handle(const sf::Event& event)
{
    if (state_stack.empty())
    {
        return;
    }

    State* active_state = state_stack.top();
    if (event.type == sf::Event::KeyPressed)
    {
        const std::string id = active_state->find_id();

        if (id == "Game")
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                pause_game();
            }
            if(event.key.code == sf::Keyboard::Enter)
            {
                if(auto* gameover = dynamic_cast<GameState*>(active_state))
                {
                    if(gameover -> is_game_over())
                    {
                        go_menu();
                    }
                }
            }
        }
        else if (id == "Pause")
        {
            if (event.key.code == sf::Keyboard::Space)
            {
                int idx = active_state->get_selected_index();

                if (idx == 0)
                {
                    state_stack.pop();
                }
                else if (idx == 1)
                {
                    active_state->open_instructions();
                }
                else if (idx == 2)
                {
                    settings.set_volume();
                }
                else if (idx == 3)
                {
                    go_menu();
                }
            }
        }
        else if (id == "Menu")
        {
            if (event.key.code == sf::Keyboard::Space)
            {
                if (auto* menu = dynamic_cast<MenuState*>(active_state))
                {
                    // Om vi redan visar highscore: ignorera Space
                    if (menu->showhighscore_active)
                    {
                        // Gör inget, ESC hanteras i MenuState::handle
                    }
                    else
                    {
                        int idx = menu->get_selected_index();

                        if (idx == 0)
                        {
                            init_game();
                        }
                        else if (idx == 1)
                        {
                            menu->showhighscore();
                        }
                        else if (idx == 2)
                        {
                            active_state->open_instructions();
                        }
                        else if (idx == 3)
                        {
                            settings.set_volume();
                        }
                        else if (idx == 4)
                        {
                            request_quit();
                        }
                    }
                }
            }
        }
    }

    if (!state_stack.empty())
    {
        state_stack.top()->handle(event);
    }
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

std::string State::normalize_name(const std::string& s)
{
    std::size_t start = 0;
    std::size_t end   = s.size();

    // trimma vänster
    while (start < end && std::isspace(static_cast<unsigned char>(s[start])))
        ++start;

    // trimma höger
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
        --end;

    return s.substr(start, end - start);
}

void State::load_data_from_files(const std::string& filename)
{
    highscore_list.clear();
    std::ifstream file(filename); 

    if (!file.is_open())
    {
        std::cerr << "Kunde inte öppna highscore-fil: " << filename << "\n";
        return;
    }

    std::string name;
    int wins;

    while (file >> name >> wins)
    {
        Score s;
        s.player_name = name;
        s.win_score   = wins;
        highscore_list.push_back(s);
    }
}


void State::sort_data()
{
    std::sort(highscore_list.begin(), highscore_list.end(),
            [](const Score& a, const Score& b)
            {
                return a.win_score > b.win_score;
            });
}

std::string winner_name; 

void State::update_data(const std::string& player_name)
{
    std::string cleaned = normalize_name(player_name);
    bool found = false; 

    for (auto& entry : highscore_list)
    {
        // normalisera även gamla entries, ifall någon redan ligger med whitespace
        std::string existing_clean = normalize_name(entry.player_name);

        if (existing_clean == cleaned)
        {
            // se till att lagrat namn också är normaliserat
            entry.player_name = cleaned;
            entry.win_score += 1;
            found = true;
            break;
        }
    }

    if (!found)
    {
        Score new_score;
        new_score.player_name = cleaned;
        new_score.win_score   = 1;
        highscore_list.push_back(new_score);
    }

    sort_data();
    save_data("highscores.txt");
}



void State::save_data(const std::string& filename)
{
    std::ofstream file(filename);   // <-- använd parametern
    if (!file.is_open())
    {
        std::cerr << "Kunde inte skriva till highscore-filen: " << filename << "\n";
        return;
    }

    for (const auto& s : highscore_list)
    {
        file <<s.player_name<<" "<<s.win_score<<"\n";
    }
}

void State::open_instructions()
{
    sf::RenderWindow instructionsWindow(sf::VideoMode(
        windowSize.x, windowSize.y), "Instructions");
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    vector<string> lines{
        "INSTRUCTIONS", "", "Player1 uses button A and D to move forward and backwards and Player2 uses the arrowbuttons", 
        "", "When it's your turn you start by changing position, thereafter you press SPACE to enter the shootingstate",
        "You start by setting the trajectory  by pressing SPACE when the arrow points in the direction you want, then press SPACE again to set the force.", 
        "Here, you also have an arrow to choose the force.",
        "", "If you hit your opponent, their health decreases and it's Player2's turn after you have pressed SPACE again. Player2 does the same thing",
        "", "You win when your opponent has zero health for both their players", "", 
        "If you press Escape you Pause the game, and if you want to quit you press escape, then go to main menu and then click on Quit in the menu options", "", 
        "To exit Game Intructions: press Escape", "To --cheat-kill-- player2 press buttom k"
    };
    vector <sf::Text> textLines;
    textLines.reserve(lines.size());
    float center_x = static_cast<float>(windowSize.x) / 2.f;
    float start_y = static_cast<float>(windowSize.y) * 0.15f;
    unsigned int baseSize = 24;
    float y_step = 40.f;
    for(size_t i = 0; i < lines.size(); ++i)
    {
        sf::Text text;
        text.setFont(font);
        text.setString(lines[i]);
        if(i == 0)
        {
            text.setCharacterSize(baseSize + 8);
        }
        else
        {
            text.setCharacterSize(baseSize);
        }
        text.setFillColor(sf::Color::White);
        center_origin_text(text);
        text.setPosition(center_x, start_y + static_cast<float>(i)*y_step);
        textLines.push_back(text);
    }
    while (instructionsWindow.isOpen())
    {
        sf::Event event;
        while(instructionsWindow.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
            {
                instructionsWindow.close();
            }
            if(event.type == sf::Event::KeyPressed)
            {
                if(event.key.code == sf::Keyboard::Escape)
                {
                    instructionsWindow.close();
                }
            }
        }
        instructionsWindow.clear(sf::Color(30, 30, 30));
        for(const auto& t:textLines)
        {
            instructionsWindow.draw(t);
        }
        instructionsWindow.display();
    }
}

void State::check_win_cond()
{
    if(!match_won)
    {
        if (auto game = dynamic_cast<GameState*>(state_stack.top()))
        {
            if( (game -> return_active_game()) ) //kollar ifall vi har initierat spelet
            {
                    if (game -> check_last_player()) 
                    {
                        Player* winner {game -> return_last_play()};
                        std::string name {winner -> return_player_name()};
                        std::cout << "spelare" << name << std::endl;
                        update_data(name);

                        /////
                        //Här kan du implemenera isak
                        //update_data(name);

                        /////////
                        game -> set_game_over(name);
                        match_won = true; 
                    }
            }
        }
    }
}

void State::center_origin_text(sf::Text& text)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
    bounds.top + bounds.height / 2.f);
}

void State::setup_text(sf::Text& text, const sf::Font& font, const std::string& str, unsigned int charSize, sf::Color color)
{
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(charSize);
    text.setFillColor(color);
}

////////////////////
PauseState::PauseState(const sf::Vector2u& windowSize, Settings& settings)
    :State(windowSize, settings), texture{}, my_id{"Pause"}
{
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    vector<string> labels{ "Resume", "Instructions", "Settings", "Go to Menu"};
    options.clear();
    float y_step = 60.f;
    float totalHeight = y_step * static_cast<float>(labels.size());
    float start_y = (static_cast<float>(windowSize.y) - totalHeight) / 2.f;
    float center_x = static_cast<float>(windowSize.x) / 2.f;

    for(size_t i = 0; i < labels.size(); ++i)
    {
        sf::Text text;
        setup_text(text, font, labels[i], 32, sf::Color::Black);
        center_origin_text(text);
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
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    vector<string> labels{ "New game", "Highscore", "Instructions", "Settings", "Quit"};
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


        center_origin_text(text);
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
    if(showhighscore_active)
    {
        for(auto& t : highscoresTexts)
        {
            t.setFillColor(sf::Color::Black);
            window.draw(t);
        }
    }
    else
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
    }
}

void MenuState::handle(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (showhighscore_active)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                showhighscore_active = false;
            }
            return;
        }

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
}

void MenuState::showhighscore()
{
    highscoresTexts.clear();
    sf::Text title;
    title.setFont(font);
    title.setString("Highscore");
    title.setCharacterSize(36);
    title.setFillColor(sf::Color::Black);
    center_origin_text(title);
    title.setPosition(static_cast<float>(windowSize.x) / 2.f, 80.f);
    highscoresTexts.push_back(title);
    std::size_t max_rows = std::min<std::size_t>(highscore_list.size(), 10);

    float y_start = 140.f;
    float y_step  = 40.f;
    float center_x = static_cast<float>(windowSize.x) / 2.f;

    for (std::size_t i = 0; i < max_rows; ++i)
    {
        const auto& s = highscore_list[i];

        sf::Text line;
        line.setFont(font);
        line.setString(std::to_string(i + 1) + ". " + s.player_name + " - " + std::to_string(s.win_score));
        line.setCharacterSize(28);
        line.setFillColor(sf::Color::Black);

        center_origin_text(line);
        line.setPosition(center_x, y_start + static_cast<float>(i) * y_step);

        highscoresTexts.push_back(line);
    }
    showhighscore_active = true;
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
    :State(windowSize, settings), object{} , my_id{"Game"}, proj_collision{false}, backgroundTexture{}, 
    backgroundSprite{}
{
    if(!nameFont.loadFromFile("images/font.ttf"))
    {
        throw std::runtime_error("Kunde inte ladda font i GameState");
    }
    //Namn-prompt
    promptText.setFont(nameFont);
    promptText.setCharacterSize(32);
    promptText.setFillColor(sf::Color::Blue);
    promptText.setString("Enter name for player 1:");
    center_origin_text(promptText);
    promptText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f - 50.f);

    inputText.setFont(nameFont);
    inputText.setCharacterSize(28);
    inputText.setFillColor(sf::Color::Blue);
    inputText.setString("");
    center_origin_text(inputText);
    inputText.setPosition(promptText.getPosition().x, promptText.getPosition().y + 40.f);

    //GameOver-prompt
    gameOverText.setFont(nameFont);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::Yellow);
    gameOverText.setString("");

    center_origin_text(gameOverText);
    gameOverText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f);

    game_started = false; //Spelet startar efter namn
    game_over = false; // Ingen har vunnit från början
};

void GameState::setup_players()
{
    float xSize = windowSize.x;
    float ySize = windowSize.y;

    GameObjects* player_1{new Player((xSize*25)/100, 100.0f, 1, player1_name)};
    GameObjects* player_2{new Player((xSize*75)/100, 100.0f, 2, player2_name)};
    GameObjects* player_3{new Player((xSize*5)/100, 100.0f, 1, player1_name)};
    GameObjects* player_4{new Player((xSize*95)/100, 100.0f, 2, player2_name)};

    players.push_back(player_1);
    players.push_back(player_2);
    object.push_back(player_1);
    object.push_back(player_2);
    players.push_back(player_3);
    players.push_back(player_4);
    object.push_back(player_3);
    object.push_back(player_4);

    //Bakgrund
    if (!backgroundTexture.loadFromFile("images/background.png"))
    {
        throw runtime_error("Kunde inte ladda bakgrund");
    }

    backgroundSprite.setTexture(backgroundTexture);
    sf::Vector2u backSize = backgroundTexture.getSize();
    backgroundSprite.setOrigin(backSize.x / 2.f, backSize.y / 2.f);
    backgroundSprite.setPosition(xSize / 2, ySize / 2);

    float scaleX = xSize / backSize.x;
    float scaleY = ySize / backSize.y;

    float finalScale = std::max(scaleX, scaleY);
    backgroundSprite.setScale(finalScale, finalScale);

    //Floor 
    load_pattern_file("level.txt");
    generate_floors();

    //Vägg i mitten (ActiveWall)
    int t = get_type_of_map();
    float floorHeight = 0.f; 

    if(t == 0)
    {
        floorHeight = 40.f;
    }

    if(t == 1)
    {
        floorHeight = 120.f;
    }

    if(t == 2) 
    {
        floorHeight = 50.f;
    } 

    if(t == 3) 
    {
        floorHeight = 40.f;
    }

    
    sf::Vector2f wallSize(40.f, 200.f);
    sf::Vector2f wallPos(
        (xSize - wallSize.x) / 2.f,
        ySize - floorHeight - wallSize.y
    );

    GameObjects* midWall = new ActiveWall(wallSize, wallPos);
    object.push_back(midWall);

    //PassiveWalls
    // Vänster vägg
    GameObjects* leftWall = new PassiveWall(
        sf::Vector2f{1.f, ySize},
        sf::Vector2f{0.f, 0.f}
    );
    object.push_back(leftWall);

    // Höger vägg
    GameObjects* rightWall = new PassiveWall(
        sf::Vector2f{1.f, ySize},
        sf::Vector2f{xSize - 1.f, 0.f}
    );
    object.push_back(rightWall);

    // Tak
    GameObjects* ceiling = new PassiveWall(
        sf::Vector2f{xSize, 1.f},
        sf::Vector2f{0.f, 0.f}
    );
    object.push_back(ceiling);

    players[player_index]->set_turn(0); // player 1 startar

    player1label.setFont(nameFont);
    player1label.setString(player1_name);
    player1label.setCharacterSize(24);
    player1label.setFillColor(sf::Color::Black);
    player1label.setPosition(10.f, 10.f);

    player2label.setFont(nameFont);
    player2label.setString(player2_name);
    player2label.setCharacterSize(24);
    player2label.setFillColor(sf::Color::Black);
    sf::FloatRect b = player2label.getLocalBounds();
    player2label.setOrigin(b.left + b.width, b.top); // origin = övre högra hörnet
    player2label.setPosition(static_cast<float>(windowSize.x) - 10.f, 10.f);

    game_started = true; //spelet börjar efter namn
};


GameState::~GameState()
{
    settings.getSoundManager().stop();
    for (auto* obj : object)
        delete obj;

    object.clear();
}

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
    if(!game_started)
    {
        return;
    }
    if(game_over)
    {
        return;
    }
   //sf::Vector2f old_position {(players[player_index] -> get_position())};
    if (goPause)
    {
        std::cout << "Lösningar för att komma till menu" << std::endl;
    }

    for (auto& obj1 : object)
    {
        for (auto& obj2 : object )
        {
            if (obj1 == obj2)
            {
                continue; //vill ej kolla kollision med sig själv
            }
            if(auto player = dynamic_cast<Player*>(obj1))
            {
                check_map_collision(player,obj2);
                GameObjects* act_proj{player -> return_active_proj()};
                check_proj_collision(act_proj,obj2);
                
            }
        }
       
    }
    for (GameObjects* obj : object) //tar in alla spel objekt, och uppdaterar
    {
        obj->update(dt); 
    }
    
    return;
}

void GameState::render(sf::RenderWindow& window)
{
    if(!game_started)
    {
        window.draw(promptText);
        window.draw(inputText);
        return;
    }
    window.draw(backgroundSprite);
    for (GameObjects* obj : object) //tar in alla spel objekt, och uppdaterar window
    {
        obj->render(window); 
    }
    window.draw(player1label);
    window.draw(player2label);
    if (game_over)
    {
        sf::RectangleShape overlay;
        overlay.setSize(sf::Vector2f(windowSize.x, windowSize.y));
        overlay.setFillColor(sf::Color(0, 0, 0, 150)); //halvtransparent svart
        window.draw(overlay);
        window.draw(gameOverText);
    }

}

void GameState::handle(const sf::Event& event)
{
    if(!game_started)
    {
        if(event.type == sf::Event::TextEntered)
        {
            sf::Uint32 unicode = event.text.unicode;
            if(unicode == 8) //backspace
            {
                if(!currentInput.empty())
                {
                    currentInput.pop_back();
                }
            }
            else if(unicode >= 32 && unicode <127) //skrivbara ASCII-tecken
            {
                currentInput.push_back(static_cast<char>(unicode));
            }
            inputText.setString(currentInput);
            center_origin_text(inputText);
            inputText.setPosition(
                promptText.getPosition().x,
                promptText.getPosition().y + 40.f
            );
        }
        else if(event.type == sf::Event::KeyPressed)
        {
            if(event.key.code == sf::Keyboard::Enter)
            {
                if(currentInput.empty())
                {
                    return;
                }
                if(currentPlayerForName ==1)
                {
                    player1_name = currentInput;
                    currentInput.clear();
                    inputText.setString("");
                    center_origin_text(inputText);
                    inputText.setPosition(
                        promptText.getPosition().x,
                        promptText.getPosition().y + 40.f
                    );
                    currentPlayerForName = 2;
                    promptText.setString("Enter name for player 2:");
                    center_origin_text(promptText);
                }
                else
                {
                    player2_name = currentInput;
                    currentInput.clear();
                    inputText.setString("");
                    setup_players();
                }
            }
        }
    }
    else if(event.type == sf::Event::KeyPressed)
    {
        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                //goPause = true;
            }
            if (event.key.code == sf::Keyboard::Space)
            {
                proj_collision = false;
                next_turn();
                //Vi byter tur genom space
            }        
            if (event.key.code == sf::Keyboard::K)
            {
                cheat_kill_all_players();
            }
        }

    //object[player_index] -> handle(event);
        for (GameObjects* obj : object) //tar in alla spel objekt, och skickar med input
        {
            obj->handle(event); 
        }
            
        return;
    }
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
    std::cout << curr_state << std::endl;
    if (proj_collision)
    {
        //std::cout << "kmr vi till state == 3?"<<std::endl;
        players[player_index] -> set_turn(-1);      
         //players[player_index] -> set_proj_state(-1)
        player_index = (player_index + 1) % players.size();
        players[player_index] -> set_turn(0); 
        curr_state = players[player_index] -> return_state();
        //std::cout << curr_state << std::endl;
    }
    else
    {
        //std::cout << "kmr vi till else saken innan update??"<<std::endl;
        //std::cout << curr_state << "innan update else "<<  std::endl;
        players[player_index] -> set_turn(curr_state + 1);
        curr_state = players[player_index] -> return_state();
        //std::cout << curr_state << "efter update else "<<  std::endl;
    }
}

void GameState::rearrange_order()
{
    std::string previous_player{};

    for(size_t i = 0; i < players.size(); i++)
    {
        if(auto player = dynamic_cast<Player*>(players[i]))
        {
            if(previous_player == player->return_player_name())
            {
                if(previous_player == player1_name)
                {
                    std::cout << "Byter ordning 1" << std::endl;
                    std::swap(players[1], players[2]);
                }
                else
                {
                    std::cout << "Byter ordning 2" << std::endl;
                    std::swap(players[0], players[2]);
                }
                break;
            }

            previous_player = player->return_player_name();
        } 
    }
}

string GameState::find_id()
{
    return my_id;
}

void GameState::check_map_collision(GameObjects* player, GameObjects* obj2)
{
    if(auto terrain = dynamic_cast<Floor*>(obj2))
    {
        if ( player -> collides(terrain) )
        {
            float terrainTop = terrain->get_position().y;
            player -> set_position(sf::Vector2f {player->get_position().x, terrainTop});
        }
    }

    if(auto wall = dynamic_cast<ActiveWall*>(obj2))
    {
        if ( player -> collides(wall) )
        {   
            wallCollision(wall, player);
        }
    }
    if(auto wall = dynamic_cast<PassiveWall*>(obj2))
    {
        if ( player -> collides(wall) )
        {   
            wallCollision(wall, player);
        }
    }

}

void GameState::wallCollision(GameObjects* const& wall, GameObjects* const& player) const
{
    sf::FloatRect p = player->bounds();
    sf::FloatRect w = wall->bounds();

    float pRight = p.left + p.width;
    float wRight = w.left + w.width;

    if(pRight > w.left && p.left < w.left)
    {
        player -> set_position(sf::Vector2f {w.left - p.width/2,player->get_position().y});  
    }
    else if(p.left < wRight && pRight > wRight)
    {
        player -> set_position(sf::Vector2f {wRight + p.width/2,player->get_position().y}); 
    } 
}

void GameState::check_proj_collision(GameObjects* act_proj, GameObjects* obj2)
{
    //std::cout << proj_collision << std::endl;
    if (!proj_collision)
    {
        if (auto other_player = dynamic_cast<Player*>(obj2))
        {
            if (act_proj -> collides(other_player))
            {
                auto* proj = static_cast<Projectiles*>(act_proj);
                float taken_damage {proj -> area_damage()};
               // other_player->takeDamage(taken_damage);
                other_player->takeDamage(200);
                remove_dead_player();
                rearrange_order();
                for(GameObjects* p: players)
                {
                    if(auto player = dynamic_cast<Player*>(p))
                    {
                        std::cout << player->return_player_name() << std::endl;
                    }
                }

                std::cout << "heeej"<<std::endl;
                proj_collision = true;
            }
        }
        else if (auto walls = dynamic_cast<PassiveWall*>(obj2))
        {
            if (act_proj -> collides(walls))
            {
                if ((act_proj -> return_state()) == 2)
                {

                    std::cout << "vägg träffad"<<std::endl;
                }
            }
        }
        else if (auto floor = dynamic_cast<Floor*>(obj2))
        {
            if (act_proj -> collides(floor))
            {
                if ((act_proj -> return_state()) == 2)
                {
                    if (auto proj = dynamic_cast<Bomb*>(act_proj))
                    {
                        proj -> bounce();

                        if ((proj -> has_bounced)) //ska vara explode
                        {
                            proj_collision = true;
                            proj -> spawn_projectile();
                            next_turn();
                            
                        }
                        std::cout << "golv träffad"<<std::endl;
                    }
                    else
                    {
                        //std::cout << "golv träffad av ickebomb"<<std::endl;
                        if (auto curr_proj = dynamic_cast<Projectiles*>(act_proj))
                        {
                            std::cout << "vi kollerdearar fortfarande"<<std::endl;
                            proj_collision = true;
                            curr_proj -> spawn_projectile();
                            next_turn();

                        }
                    }
                }

            }
        }
    }
}

void GameState::remove_dead_player()
{
    for (std::size_t i = 0; i < players.size(); )
    {
        if (auto* play = dynamic_cast<Player*>(players[i]))
        {
            if (play->return_health() <= 0)
            {
                GameObjects* victim = players[i]; // samma pekare som 'play'

                // 1. Ta bort från object-listan
                auto it = std::find(object.begin(), object.end(), victim);
                if (it != object.end())
                {
                    std::cout << "hitta samma"<<std::endl;
                    object.erase(it);
                }
                delete play;
                players.erase(players.begin() + i);
                /*
                Jag tar för tillfället inte hänsyn till vilken spelare som dör
                eftersom vi turordningen just nu bara iterarar över spelarena och 
                inte vilket Id de tillhör så dödar du rätt gubbe kan det bli din 
                tur igen
                */
                continue; // vi ökar inte i här
            }
        }
        ++i; 
    }
}

bool GameState::check_last_player() const
{
    std::string p1_name{""};
    for (GameObjects* player : players) //tar in alla spel objekt, och skickar med input
        {
            if (auto* play = dynamic_cast<Player*>(player))
            {
                if (p1_name.empty())
                {
                    p1_name = {play->return_player_name()};
                }
                else if (p1_name != play->return_player_name())
                {
                    return false;
                }
            }
        }
    return true;
}

Player* GameState::return_last_play() const
{   
    if (check_last_player())
    {
        if (auto play = dynamic_cast<Player*>(players[0]))
        {
            return play;
        }
    }
    return nullptr;
}

bool GameState::return_active_game() const
{
    return game_started;
}

void GameState::cheat_kill_all_players()
{
    for(auto* obj : players)
    {
        if(auto* p = dynamic_cast<Player*>(obj))
        {
            if(p->return_player_name() == player2_name)
            {
                p -> takeDamage(200.f);
            }
        }
    }
remove_dead_player(); 
}

void GameState::set_game_over(const string& winnerName)
{
    game_over = true;
    winner_name = winnerName;

    std::string msg = "Player " + winner_name + "wins!\nPress ENTER to continue";
    gameOverText.setString(msg);

    center_origin_text(gameOverText);
    gameOverText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f);
}

bool GameState::is_game_over() const
{
    return game_over;
}

void GameState::load_pattern_file(const std::string& filename)
{
        std::ifstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Kunde inte öppna banfil: " + filename);
    }

    patternLines.clear();
    std::string line;
    while (std::getline(file, line))
    {
        // skippa tomma rader och kommentarer
        if (line.empty() || line[0] == '#')
            continue;

        patternLines.push_back(line);
    }

    if (patternLines.size() % 4 != 0)
    {
        throw std::runtime_error("Antal rader i banfilen är inte delbart med 4!");
    }
}

bool GameState::parse_pattern_line(const std::string& line,
                                   char& typeChar,
                                   sf::Vector2f& size,
                                   sf::Vector2f& pos)
{
    std::stringstream ss(line);

    char colon1, colon2;
    char paren1, paren2;
    char comma1, comma2;

    // Förväntat format: A: (w,h): (x,y)

    if (!(ss >> typeChar)) return false;              // A
    if (!(ss >> colon1) || colon1 != ':') return false;

    if (!(ss >> paren1) || paren1 != '(') return false;
    if (!(ss >> size.x)) return false;
    if (!(ss >> comma1) || comma1 != ',') return false;
    if (!(ss >> size.y)) return false;
    if (!(ss >> paren2) || paren2 != ')') return false;

    if (!(ss >> colon2) || colon2 != ':') return false;

    if (!(ss >> paren1) || paren1 != '(') return false;
    if (!(ss >> pos.x)) return false;
    if (!(ss >> comma2) || comma2 != ',') return false;
    if (!(ss >> pos.y)) return false;
    if (!(ss >> paren2) || paren2 != ')') return false;

    return true;
}

void GameState::generate_floors()
{
    if (patternLines.empty()) return;
    if (patternLines.size() % 4 != 0) return;

    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(0, 3); // 0 = A, 1 = B, 2 = C, 3 = D
    int offset = dist(rng); 
    type_of_map = offset;

    std::size_t segments = patternLines.size() / 4;

    for (std::size_t seg = 0; seg < segments; ++seg)
    {
        std::size_t lineIndex = seg * 4 + offset;

        char typeChar;
        sf::Vector2f size;
        sf::Vector2f pos;

        if (!parse_pattern_line(patternLines[lineIndex], typeChar, size, pos))
        {
            continue;
        }

        GameObjects* floor = new Floor(size, pos);
        object.push_back(floor);
    }
}

int GameState::get_type_of_map() const 
{
    return type_of_map;
}


