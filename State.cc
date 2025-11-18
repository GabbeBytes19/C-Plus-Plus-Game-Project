#include "State.h"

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

void State::update(sf::Time dt)
{
    return;
}

void State::render(sf::RenderWindow& window)
{
    return;
}

void State::handle(const sf::Event& event)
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

void PauseState::update(sf::Time dt)
{
    return;
}

void PauseState::render(sf::RenderWindow& window)
{
    return;
}

void PauseState::handle(const sf::Event& event)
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

void MenuState::update(sf::Time dt)
{
    return;
}

void MenuState::render(sf::RenderWindow& window)
{
    return;
}

void MenuState::handle(const sf::Event& event)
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

void GameState::update(sf::Time dt)
{
    return;
}

void GameState::render(sf::RenderWindow& window)
{
    return;
}

void GameState::handle(const sf::Event& event)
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

/*
int main()
{

    return 0;
}
*/
