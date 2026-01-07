#pragma once
#include <stack>
#include <string>
#include <iostream>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/System/Time.hpp>

#include "State.h"
#include "settings.h"

// forward-deklarera era states (inkludera .h där de faktiskt definieras om du vill)
class MenuState;
class PauseState;
class GameState;

class StateManager
{
public:
    StateManager(const sf::Vector2u& windowSize, Settings& settings);
    ~StateManager();

    void update(sf::Time dt);
    void render(sf::RenderWindow& window);
    void handle(sf::RenderWindow& window, const sf::Event& event);

    bool wants_quit() const { return quit_requested; }
    void go_menu(); // start-state

private:
    State* makeState(const std::string& requested_state);

    std::stack<State*> state_stack;
    sf::Vector2u windowSize;
    Settings& settings;
    bool quit_requested = false;
    bool instructions_active = false; // om ni vill flytta instructions dit senare (valfritt)
};
