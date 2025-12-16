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
{
    load_data_from_files("highscores.txt");
    sort_data();
};

State::~State()
{
    while(!state_stack.empty())
    {
        delete state_stack.top();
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
            settings.getSoundManager().stop();
            gameMusicPlaying = false;
        }
    }
    active -> update(dt);
}

void State::render(sf::RenderWindow& window)
{
    if(settings.isOpen())
    {
        settings.render(window);
        return;
    }
    state_stack.top() -> render(window);
    if(instructions_active)
    {
        render_instructions(window);
        return;
    }
}

void State::handle(sf::RenderWindow& window, const sf::Event& event)
{
    if (state_stack.empty())
    {
        return;
    }
    if (settings.isOpen())
    {
        settings.handle(window, event);
        if(event.type == sf::Event::Resized)
        {
            settings.applyLayout(window);
        }
        return;
    }
    if(instructions_active)
    {
        handle_instructions(event);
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
            if (event.key.code == sf::Keyboard::Enter)
            {
                int idx = active_state->get_selected_index();

                if (idx == 0)
                {
                    delete state_stack.top();
                    state_stack.pop();
                }
                else if (idx == 1)
                {
                    this->open_instructions();
                    return;
                }
                else if (idx == 2)
                {
                    settings.open(window);
                    return;
                }
                else if (idx == 3)
                {
                    go_menu();
                }
            }
        }
        else if (id == "Menu")
        {
            if (event.key.code == sf::Keyboard::Enter)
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
                            this -> open_instructions();
                            return;
                        }
                        else if (idx == 3)
                        {
                            settings.open(window);
                            return;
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
        state_stack.top()->handle(window, event);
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
bool State::instructions_is_open() const
{
    return instructions_active;
}

void State::open_instructions()
{
    if(!itexture.loadFromFile("images/background.png"))
    {
        throw runtime_error("Kunde inte ladda bakgrund");
    }
    isprite.setTexture(itexture);
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    sf::Vector2u texSize = itexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(windowSize.y) / static_cast<float>(texSize.y);
    isprite.setScale(scaleX, scaleY);
    isprite.setPosition(0.f, 0.f);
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
    ilines.reserve(lines.size());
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
        text.setFillColor(sf::Color::Black);
        center_origin_text(text);
        text.setPosition(center_x, start_y + static_cast<float>(i)*y_step);
        ilines.push_back(text);
    }
   /* while (instructionsWindow.isOpen())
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
        instructionsWindow.clear();
        instructionsWindow.draw(sprite);
        for(const auto& t:textLines)
        {
            instructionsWindow.draw(t);
        }
        instructionsWindow.display();
    }
        */
    instructions_active = true;
}
void State::handle_instructions(const sf::Event& event)
{
    if(!instructions_active)
    {
        return;
    }
    if(event.type == sf::Event::KeyPressed)
    {
        if(event.key.code == sf::Keyboard::Escape)
        {
            instructions_active = false;
        }
    }
}
void State::render_instructions(sf::RenderWindow& window)
{
    if(!instructions_active)
    {
        return;
    }
    window.draw(isprite);
    for(const auto& t: ilines)
    {
        window.draw(t);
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
    if(!texture.loadFromFile("images/background.png"))
    {
        throw runtime_error("Kunde inte ladda bakgrund");
    }
    sprite.setTexture(texture);
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    if(!titlefont.loadFromFile("images/titlefont.ttf"))
    {
        throw runtime_error("Kunde inte ladda titelfont");
    }
    sf::Vector2u texSize = texture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(windowSize.y) / static_cast<float>(texSize.y);
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(0.f, 0.f);
    setup_text(titletext, titlefont, "PAUSE", 72, sf::Color(255, 165, 0));
    titletext.setOutlineColor(sf::Color::Black);
    titletext.setOutlineThickness(3.f);
    center_origin_text(titletext);
    titletext.setPosition(static_cast<float>(windowSize.x) / 2.f, static_cast<float>(windowSize.y)*0.15f);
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

void PauseState::update(sf::Time /*dt*/) 
{
    return;
}

void PauseState::render(sf::RenderWindow& window)
{
    window.draw(sprite);
    window.draw(titletext);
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

void PauseState::handle(sf::RenderWindow& /*window*/, const sf::Event& event)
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
    :State(windowSize, settings), my_id{"Menu"}
{
    if(!mtexture.loadFromFile("images/menu.png"))
    {
        throw runtime_error("Kunde inte ladda menybakgrund");
    }
    msprite.setTexture(mtexture);
    if(!font.loadFromFile("images/font.ttf"))
    {
        throw runtime_error("Kunde inte ladda font");
    }
    if(!titlefont.loadFromFile("images/titlefont.ttf"))
    {
        throw runtime_error("Kunde inte ladda titelfont");
    }
    sf::Vector2u texSize = mtexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(windowSize.y) / static_cast<float>(texSize.y);
    msprite.setScale(scaleX, scaleY);
    msprite.setPosition(0.f, 0.f);
    setup_text(menutitle, titlefont, "THE FIGHT OF CORSON", 72, sf::Color(255, 165, 0));
    menutitle.setOutlineColor(sf::Color::Black);
    menutitle.setOutlineThickness(3.f);
    center_origin_text(menutitle);
    menutitle.setPosition(static_cast<float>(windowSize.x) / 2.f, static_cast<float>(windowSize.y)*0.15f);
    vector<string> labels{ "New game", "Highscore", "Instructions", "Settings", "Quit"};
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

void MenuState::update(sf::Time /*dt*/)
{
    return;
}

void MenuState::render(sf::RenderWindow& window)
{
    if(showhighscore_active)
    {
        window.draw(hsprite);
        window.draw(hstitle);
        for(auto& t : highscoresTexts)
        {
            t.setFillColor(sf::Color::Black);
            window.draw(t);
        }
    }
    else
    {
        window.draw(msprite);
        window.draw(menutitle);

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

void MenuState::handle(sf::RenderWindow& /*window*/, const sf::Event& event)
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
    if(!htexture.loadFromFile("images/background.png"))
    {
        throw runtime_error("Kunde inte ladda bakgrund");
    }
    hsprite.setTexture(htexture);
    sf::Vector2u texSize = htexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / static_cast<float>(texSize.x);
    float scaleY = static_cast<float>(windowSize.y) / static_cast<float>(texSize.y);
    hsprite.setScale(scaleX, scaleY);
    hsprite.setPosition(0.f, 0.f);

    setup_text(hstitle, titlefont, "Highscore", 72, sf::Color(255, 165, 0));
    hstitle.setOutlineColor(sf::Color::Black);
    hstitle.setOutlineThickness(3.f);
    center_origin_text(hstitle);
    hstitle.setPosition(static_cast<float>(windowSize.x) / 2.f, static_cast<float>(windowSize.y)*0.15f);
    setup_text(title, font, "", 36, sf::Color::Black);
    center_origin_text(title);
    title.setPosition(static_cast<float>(windowSize.x) / 2.f, 80.f);
    highscoresTexts.push_back(title);
    std::size_t max_rows = std::min<std::size_t>(highscore_list.size(), 10);

    //float y_start = 140.f;
    float y_step  = 40.f;
    float title_gap = 80.f;
    float center_x = static_cast<float>(windowSize.x) / 2.f;
    float center_y = static_cast<float>(windowSize.y) / 2.f;

    float list_height = 0.f;
    if(max_rows > 0)
    {
        list_height = static_cast<float>(max_rows -1) * y_step;
    }
    float y_start = center_y - list_height / 2.f;
    float min_start = static_cast<float>(windowSize.y) * 0.15f + title_gap;
    if(y_start < min_start)
    {
        y_start = min_start;
    }
    for (std::size_t i = 0; i < max_rows; ++i)
    {
        const auto& s = highscore_list[i];

        sf::Text line;
        setup_text(line, font, std::to_string(i + 1) + ". " + s.player_name + " - " + std::to_string(s.win_score), 28, sf::Color::Black);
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
    backgroundSprite{}, current_player{1}, allowed{false}
{
    float xSize = windowSize.x;
    float ySize = windowSize.y;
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
    if(!nameFont.loadFromFile("images/font.ttf"))
    {
        throw std::runtime_error("Kunde inte ladda font i GameState");
    }
    //Namn-prompt
    setup_text(promptText, nameFont, "Enter name for player 1:", 32, sf::Color::Blue);
    center_origin_text(promptText);
    promptText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f - 50.f);

    setup_text(inputText, nameFont, "", 28, sf::Color::Blue);
    inputText.setPosition(promptText.getPosition().x, promptText.getPosition().y + 40.f);

    //GameOver-prompt
    setup_text(gameOverText, nameFont, "", 48, sf::Color::Yellow);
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
    /*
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
*/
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

    players[0]->set_turn(0); // player 1 startar

    setup_text(player1label, nameFont, player1_name, 24, sf::Color::Black);
    player1label.setPosition(10.f, 10.f);

    setup_text(player2label, nameFont, player2_name, 24, sf::Color::Black);
    sf::FloatRect b = player2label.getLocalBounds();
    player2label.setOrigin(b.left + b.width, b.top); // origin = övre högra hörnet
    player2label.setPosition(static_cast<float>(windowSize.x) - 10.f, 10.f);

    game_started = true;
     //spelet börjar efter namn
};


GameState::~GameState()
{
    settings.getSoundManager().stop();
    for (auto* obj : object)
        delete obj;
    object.clear();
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
}

void GameState::render(sf::RenderWindow& window)
{
    if(!game_started)
    {
        window.draw(backgroundSprite);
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

void GameState::handle(sf::RenderWindow& /*window*/, const sf::Event& event)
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
            if(allowed)
            {
                if (event.key.code == sf::Keyboard::Space)
                {
                    proj_collision = false;
                    next_turn();
                }  
            }     
            if (event.key.code == sf::Keyboard::K)
            {
                cheat_kill_all_players();
            }
        }
        if(allowed)
        {
            for (GameObjects* obj : object) //tar in alla spel objekt, och skickar med input
            {
                obj->handle(event); 
            } 
        }
    }
}

void GameState::play_allowed()
{
    allowed = true;
}

void GameState::next_turn()
{
    int curr_state{players[0] -> return_state()}; //hämtar player state 
    if (proj_collision)
    {
        players[0] -> set_turn(-1); //Reset:ar nuvarande karaktär

        std::rotate(players.begin(), players.begin() + 1, players.end()); //Lägger nuvarande karaktär sist

        current_player = 3-current_player; //Byter vilken spelare som ska spela

        for(size_t i{0}; i < players.size(); i++)
        {
            if(auto player = dynamic_cast<Player*>(players[i]))
            {
                if(player->return_player_id() == current_player) //Hittar första karaktär med rätt id
                {
                    player -> set_turn(0); //Startar den karaktärens tur
                    std::rotate(players.begin(), players.begin() + i, players.begin() + i + 1); //Lägger den först i listan
                    curr_state = 0;
                    break; 
                }
            }
        }
    }
    else
    {
        players[0] -> set_turn(curr_state + 1);
        curr_state = players[0]->return_state();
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
            play_allowed();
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
    if (!proj_collision)
    {
        if (auto split = dynamic_cast<Split*>(act_proj))
        {
            split_proj_collision(split,obj2);
        }
        else if (auto other_player = dynamic_cast<Player*>(obj2))
        {
            collid_proj_player(act_proj,other_player);
        }
        else if (auto walls = dynamic_cast<PassiveWall*>(obj2))
        {
            collid_pass_walls(act_proj,walls);
        }
        else if(auto floor = dynamic_cast<Floor*>(obj2))
        {
            collid_floor(act_proj,floor);
        }
        else if (auto walls = dynamic_cast<ActiveWall*>(obj2))
        {
            collid_act_walls(act_proj,walls);
        }  
    }
}

void GameState::collid_proj_player(GameObjects* const& act_proj , Player* const& other_player)
{
    if (act_proj -> collides(other_player))
    {
        auto* proj = static_cast<Projectiles*>(act_proj);
        float taken_damage {proj -> area_damage()};
        other_player->takeDamage(taken_damage);
        proj_collision = true;
        proj -> spawn_projectile();
        remove_dead_player();
        next_turn();
    }
}

void GameState::collid_act_walls(GameObjects* const& act_proj,ActiveWall* const& walls)
{
    if (act_proj -> collides(walls))
    {
        if (auto curr_proj = dynamic_cast<Projectiles*>(act_proj))
        {
            proj_collision = true;
            curr_proj -> spawn_projectile();
            next_turn();
        }
    }
}

void GameState::collid_pass_walls(GameObjects* const& act_proj, PassiveWall* const& walls)
{
    if (act_proj -> collides(walls))
    {
        if ((act_proj -> return_state()) == 2)
        {
            if (auto curr_proj = dynamic_cast<Projectiles*>(act_proj))
            {
                proj_collision = true;
                curr_proj -> spawn_projectile();
                next_turn();
            }
        }
    }
}

void GameState::collid_floor(GameObjects* const& act_proj, Floor* const& floor)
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
            }
            else
            {
                if (auto curr_proj = dynamic_cast<Projectiles*>(act_proj))
                {
                    proj_collision = true;
                    curr_proj -> spawn_projectile();
                    next_turn();
                }
            }
        }
    }
}

void GameState::split_proj_collision(Split* const& split, GameObjects* const& obj2)
{
    if ((split -> return_state()) == 2)
    {
        std::vector<sf::FloatRect> missile_pos{split -> return_split_pos()};
        for (size_t i{}; i < missile_pos.size(); i++)
        {
            if (missile_pos[i].intersects(obj2->bounds()))
            {
                if (auto other_player = dynamic_cast<Player*>(obj2))
                {
                    float taken_damage {split -> area_damage()}; 
                    other_player->takeDamage(taken_damage); //
                }
                split->remove_splits(i);
            }
        }
    }
    if (split -> return_collision_amount() == 3 or (split->collides(obj2)))
    {
        proj_collision = true;
        split -> spawn_projectile();
        remove_dead_player();
        next_turn();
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
                    object.erase(it);
                }
                delete play;
                players.erase(players.begin() + i);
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

    std::string msg = "Player " + winner_name + " wins!\nPress ENTER to continue";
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
        throw std::runtime_error("Kunde inte öppna banfil: " + filename);

    patternLines.clear();

    // default = random om man inte hittar raden
    type_of_map = -1000;

    std::string line;
    while (std::getline(file, line))
    {
        // trimma enkel CR (om Windows-radslut råkar smyga in)
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        // skippa tomma rader och kommentarer
        if (line.empty() || line[0] == '#')
            continue;

        // specialrad: How_to_generate_map: X
        // Ex: "How_to_generate_map: -1000"
        if (line.rfind("How_to_generate_map:", 0) == 0)
        {
            std::stringstream ss(line);
            std::string key;
            char colon;
            int value;

            ss >> key >> colon >> value; // key="How_to_generate_map:" (beroende på mellanslag)
            // robustare:
            // vi kan istället plocka efter ':' manuellt
            auto pos = line.find(':');
            if (pos != std::string::npos)
            {
                try {
                    value = std::stoi(line.substr(pos + 1));
                    type_of_map = value; // -1000 eller 0..3
                } catch (...) {
                    throw std::runtime_error("Fel format på How_to_generate_map-raden: " + line);
                }
            }
            continue; // ska inte in i patternLines
        }

        // annars är det en vanlig A/B/C/D rad
        patternLines.push_back(line);
    }

    if (patternLines.empty())
        throw std::runtime_error("Ingen ban-data hittades i filen: " + filename);

    if (patternLines.size() % 4 != 0)
        throw std::runtime_error("Antal rader i banfilen (A/B/C/D) är inte delbart med 4!");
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
    std::uniform_int_distribution<int> dist(0, 3);

    int offset = 0;

    if (type_of_map == -1000)
    {
        // random map
        offset = dist(rng);
        type_of_map = offset; // spara vilken som faktiskt valdes
    }
    else
    {
        // manuell map: 0..3
        if (type_of_map < 0 || type_of_map > 3)
            throw std::runtime_error("How_to_generate_map måste vara -1000 eller 0..3");

        offset = type_of_map;
    }

    std::size_t segments = patternLines.size() / 4;

    for (std::size_t seg = 0; seg < segments; ++seg)
    {
        std::size_t lineIndex = seg * 4 + offset;

        char typeChar;
        sf::Vector2f size;
        sf::Vector2f pos;

        if (!parse_pattern_line(patternLines[lineIndex], typeChar, size, pos))
            continue;

        object.push_back(new Floor(size, pos));
    }
}


int GameState::get_type_of_map() const 
{
    return type_of_map;
}


