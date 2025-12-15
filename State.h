#pragma once
#include <stack>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <random>
#include <SFML/System.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics.hpp>
#include "gameobjects.h"
#include "player.h"
#include "settings.h"
#include "terrain.h"

class Setiings;

class State
{
public:
    State(const sf::Vector2u& windowSize, Settings& settings);
    virtual ~State();
    virtual void changeState(); //&stack ska tas in 
    virtual void popState(); //&Stack ska tas in
    virtual void pushState(); //&Stack ska tas in
    void clear();
    virtual void update(sf::Time dt);
    virtual void render(sf::RenderWindow& window);
    virtual void handle(sf::RenderWindow& window, const sf::Event& event); //ref? const?
    void init_game();
    void pause_game();
    void go_menu();
    virtual std::string find_id();
    virtual int get_selected_index() {return 100000;}
    void request_quit();
    bool wants_quit();
    void load_data_from_files(const std::string& filename);
    void sort_data();
    void update_data(const std::string& player_name);
    void save_data(const std::string& filename);
    void open_instructions();
    static std::string normalize_name(const std::string& s);
    virtual void check_win_cond();
    virtual void center_origin_text(sf::Text& text);
    virtual void setup_text(sf::Text& text, const sf::Font& font, const std::string& str, unsigned int charSize, sf::Color color);


private:
    int temporar_variabel {}; 
    bool match_won {};

protected:
    sf::Vector2u windowSize;
    Settings& settings;
    std::stack<State*> state_stack {};
    struct Score
        {
            std::string player_name{};
            int  win_score{};
        };
    std::vector<Score> highscore_list {};
    sf::Texture texture{};
    sf::Sprite sprite{};
    sf::Vector2f velocity{100.f,0.f};
    sf::Vector2u position{0,0};
    bool goPause = false;
    bool quit_requested = false;
    sf::Font font{};
    bool gameMusicPlaying = false;
};

class PauseState :public State
{
public:
    PauseState(const sf::Vector2u& windowSize, Settings& settings);
    void update(sf::Time dt) override; 
    void render(sf::RenderWindow& window) override;
    void handle(sf::RenderWindow& /*window*/, const sf::Event& event) override;  //ref? const?

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in
    std::string find_id() override;
    int get_selected_index() override;
private:
    sf::Texture texture{};
    std::string my_id{};
    sf::Font font{};
    std::vector<sf::Text> options{};
    int selected_index = 0;
};

class MenuState :public State
{
public:
    MenuState(const sf::Vector2u& windowSize, Settings& settings);
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
    void handle(sf::RenderWindow& /*window*/, const sf::Event& event) override;

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in
    std::string find_id() override;
    int get_selected_index() override;
    void showhighscore();
    bool showhighscore_active = false;
private:
    sf::Texture texture{};
    std::string my_id{};
    sf::Font font{};
    sf::Font titlefont{};
    sf::Text titletext;
    std::vector<sf::Text> options{};
    std::vector<sf::Text> highscoresTexts;
    int selected_index = 0;

};

class GameState :public State
{
public:
    GameState(const sf::Vector2u& windowSize, Settings& settings);
    ~GameState() override;
    void update(sf::Time dt) override; //sf::Time
    void render(sf::RenderWindow& window) override;
    void handle(sf::RenderWindow& /*window*/, const sf::Event& event) override; 

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in
    std::string find_id() override;

    void gameover();
    void save_score(); //&score
    void generate_map();
    void collision();
    void check_proj_collision(GameObjects* act_proj, GameObjects* obj2);
    void check_map_collision(GameObjects* player, GameObjects* obj2);
    void remove_dead_player();
    bool check_last_player() const; 
    Player* return_last_play() const;
    bool return_active_game() const;
    void cheat_kill_all_players();
    //void load_data_from_files_map(const std::string& filename);
    void set_game_over(const std::string& winnerName);
    bool is_game_over() const;
    void play_allowed();
    void load_pattern_file(const std::string& filename);
    bool parse_pattern_line(const std::string& line, 
                            char& typeChar, 
                            sf::Vector2f& size, 
                            sf::Vector2f& pos);
    void generate_floors();
    int get_type_of_map() const;
private:
    void wallCollision(GameObjects* const& wall, GameObjects* const& player) const;
    void collid_proj_player(GameObjects* const& act_proj, Player* const& other_player);
    void collid_pass_walls(GameObjects* const& act_proj, PassiveWall* const& walls);
    void collid_act_walls(GameObjects* const& act_proj, ActiveWall* const& walls);
    void collid_floor(GameObjects* const& act_proj, Floor* const& floor);

    std::vector<GameObjects*> object {};
    std::vector<GameObjects*> players {};
    std::vector<std::string> patternLines; 
    void next_turn();
    std::size_t player_index = 0;
    std::string my_id{};
    bool game_started = false;
    sf::Font nameFont;
    sf::Text promptText;
    sf::Text inputText;
    sf::Text player1label;
    sf::Text player2label;
    std::string currentInput;
    std::string player1_name;
    std::string player2_name;
    int currentPlayerForName = 1;
    void setup_players();
    bool proj_collision{};

    sf::Texture backgroundTexture{};
    sf::Sprite backgroundSprite{};
    bool game_over = false;
    std::string winner_name;
    sf::Text gameOverText;
    int type_of_map {};
    int current_player{};
    bool allowed{};
};

