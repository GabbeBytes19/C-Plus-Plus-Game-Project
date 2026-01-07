#include "StateManager.h"
#include "State.h"

StateManager::StateManager(const sf::Vector2u& windowSize, Settings& settings)
    : windowSize(windowSize), settings(settings)
{
    go_menu(); // starta i menyn
}

StateManager::~StateManager()
{
    while (!state_stack.empty())
    {
        delete state_stack.top();
        state_stack.pop();
    }
}

void StateManager::go_menu()
{
    // om du vill: rensa stacken först
    while (!state_stack.empty())
    {
        delete state_stack.top();
        state_stack.pop();
    }
    state_stack.push(makeState("Menu"));
}

State* StateManager::makeState(const std::string& requested_state)
{
    if (requested_state == "Game")
        return new GameState(windowSize, settings);
    if (requested_state == "Pause")
        return new PauseState(windowSize, settings);
    if (requested_state == "Menu")
        return new MenuState(windowSize, settings);

    return nullptr;
}

void StateManager::update(sf::Time dt)
{
    if (state_stack.empty()) return;
    state_stack.top()->update(dt);
}

void StateManager::render(sf::RenderWindow& window)
{
    if (state_stack.empty()) return;

    // Settings overlay kvar här (ni hade det i State::render)
    if (settings.isOpen())
    {
        settings.render(window);
        return;
    }

    state_stack.top()->render(window);
}

void StateManager::handle(sf::RenderWindow& window, const sf::Event& event)
{
    if (state_stack.empty()) return;

    // Settings overlay kvar här (ni hade det i State::handle)
    if (settings.isOpen())
    {
        settings.handle(window, event);
        if (event.type == sf::Event::Resized)
            settings.applyLayout(window);
        return;
    }

    State* active = state_stack.top();
    active->handle(window, event);

    StateAction a = active->consumeAction();

    switch (a.type)
    {
        case StateActionType::Push:
        {
            if (State* s = makeState(a.target)) state_stack.push(s);
            else std::cerr << "Unknown state: " << a.target << "\n";
            break;
        }

        case StateActionType::Pop:
        {
            delete state_stack.top();
            state_stack.pop();
            if (state_stack.empty()) quit_requested = true; // valfritt
            break;
        }

        case StateActionType::Replace:
        {
            delete state_stack.top();
            state_stack.pop();
            if (State* s = makeState(a.target)) state_stack.push(s);
            else std::cerr << "Unknown state: " << a.target << "\n";
            break;
        }

        case StateActionType::Quit:
            quit_requested = true;
            break;

        case StateActionType::OpenSettings:
            settings.open(window);
            break;

        case StateActionType::OpenInstructions:
            // MINSTA: låt varje state öppna instructions själv istället
            // eller gör ett globalt overlay här senare
            // för nu: kan ni ignorera eller implementera som ni redan hade.
            break;

        default:
            break;
    }
}
