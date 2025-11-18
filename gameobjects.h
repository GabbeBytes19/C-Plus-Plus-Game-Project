#ifndef GAMEOBJECTS_H 
#define GAMEOBJECTS_H 

#include <SFML/Graphics.hpp> 

class GameObjects 
{
    protected: 
        sf::Vector2f position {}; 
        sf::Sprite sprite {}; 
        sf::FloatRect hitbox {}; 

    public: 
        GameObjects(); 

        virtual bool collides();
        virtual bool handle(const sf::Event& event);
        virtual void update(const sf::Time& delta); 
        virtual void render(sf::RenderWindow& window); 
        
        virtual ~Gameobjects(); 
}; 

#endif 

