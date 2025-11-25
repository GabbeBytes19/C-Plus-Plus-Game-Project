#pragma once
#include <stack>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <SFML/System.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics.hpp>



class State
{
public:
    State();
    virtual ~State();
    virtual void changeState(); //&stack ska tas in 
    virtual void popState(); //&Stack ska tas in
    virtual void pushState(); //&Stack ska tas in
    void clear();
    virtual void update(sf::Time dt);
    virtual void render(sf::RenderWindow& window);
    virtual void handle(const sf::Event& event); //ref? const?
private:

struct Score
{
    std::string player_name{};
    // statistik, hur och vad ska
    //sparas?
};

protected:
    std::stack<State*> state_stack {};
    std::vector<Score> highscore_list {}; 
};

class PauseState :public State
{
public:
    PauseState();
    void update(sf::Time dt) override; 
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& event) override;  //ref? const?

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in

};

class MenuState :public State
{
public:
    MenuState();
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& event) override;

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in

    void showhighscore();

};

class GameState :public State
{
public:
    GameState();
    void update(sf::Time dt) override; 
    void render(sf::RenderWindow& window) override;
    void handle(const sf::Event& event) override; 

    void changeState() override; //&stack ska tas in 
    void popState() override; //&Stack ska tas in
    void pushState() override; //&Stack ska tas in

    void gameover();
    void save_score(); //&score
    void generate_map();
    void collision();

private:
    //std::vector<GameObject*> object {};
};