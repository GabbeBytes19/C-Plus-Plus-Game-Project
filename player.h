#ifndef PLAYER_H
#define PLAYER_H
#include <vector>
#include "gameobjects.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <string>

class Player : public GameObjects
{
public:
    Player(float pos_x, float pos_y, int id, std::string& input_name);
    ~Player();

    void handle(const sf::Event& event) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

    void takeDamage(int amount);
    void set_turn(int state) override; //ändat bool
    sf::FloatRect bounds() const override;
    sf::Vector2f get_position() const override;
    void set_position(const sf::Vector2f& new_pos) override;
    int return_state() override;
    void next_proj();
    void health_pos();
    void updateHealthTexture();
    GameObjects* const& return_active_proj() const;
    int return_health() const;
    std::string return_player_name() const;
    int return_player_id() const;
    void set_proj_state(int input_state) const;
    

private:
    void load_sprites();
    void load_projectiles();
    void load_health();

    float velocityX{};
    float velocityY{};
    int activeProjectile{};
    std::vector<GameObjects*> projectiles{};
    int health{};
    sf::Texture texture{};
    int player_id{};
    //bool active_turn{};
    int active_turn{};
    float stamina{};
    bool onGround{};
    sf::Texture health_texture{};
    sf::Sprite health_sprite{};
    int proj_index{};
    std::string name{};
    float original_stam{};
};

#endif
