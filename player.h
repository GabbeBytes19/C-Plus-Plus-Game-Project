#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class Player : public GameObjects
{
public:
    Player(float pos_x, float pos_y, int id);
    void swap_projectile();
    void shoot() const;
    void move(sf::Vector2f direction);
    void takeDamage(int amount);
    void handle(const sf::Event& event) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;
    void set_turn(bool state);
    sf::FloatRect bounds() const override;
private:
    float velocityX{};
    float velocityY{};
    int activeProjectile{};
    std::vector<GameObjects*> projectiles{};
    int health{};
    sf::Texture texture{};
    int player_id{};
    bool active_turn{};
    float stamina{};
    float groundY{};
    bool onGround{};
};

#endif
