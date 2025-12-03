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

    public: 
        GameObjects(); 
        virtual ~GameObjects() = default; 

        //virtual bool collides();
        virtual void handle(const sf::Event& event); //ändrad
        virtual void update(sf::Time dt);
        virtual void render(sf::RenderWindow& window);
        bool collides(GameObjects* const other) const;
        virtual sf::FloatRect bounds() const = 0;
        virtual void set_turn(int state); //bool innan
        virtual sf::Vector2f get_position() const = 0;
        virtual void set_position(const sf::Vector2f& new_pos) = 0;
        virtual int return_state() {return 100;}
        virtual void spawn_projectile() = 0;
        
}; 

#endif 

