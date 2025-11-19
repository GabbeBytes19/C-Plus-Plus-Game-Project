#ifndef GAMEOBJECTS_H 
#define GAMEOBJECTS_H 

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class GameObjects 
{
    protected: 
        sf::Vector2f position {}; 
        sf::Sprite sprite {}; 
        sf::FloatRect hitbox {}; 

    public: 
        GameObjects(); 

        //virtual bool collides();
        virtual void handle(const sf::Event& event); //ändrad
        virtual void update(sf::Time dt);
        virtual void render(sf::RenderWindow& window);
        
        virtual ~GameObjects() = default; 
}; 

#endif 

