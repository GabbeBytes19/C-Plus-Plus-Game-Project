#pragma once
#include "soundmanager.h"
#include <algorithm>
#include <iostream>
#include <SFML/Graphics.hpp>
class Settings
{
public:
    Settings(SoundManager& sm); // vill ta in och hantera stdinstl. för volym
    //kanske smidigare att State tar in och skickar referns? 
    void setup_text(sf::Text& text, const sf::Font& font, const std::string& str, unsigned int charSize, sf::Color color);
    void center_origin_text(sf::Text& text);
    void applyLayout(sf::RenderWindow& window);
    SoundManager& getSoundManager();
    int getVolume() const;
    void open(sf::RenderWindow& window);
    void handle(sf::RenderWindow& window, const sf::Event& e);
    void render(sf::RenderWindow& window);
    bool isOpen() const;

private:
    int volume;
    int originalVolume;
    SoundManager& soundManager;
    sf::Texture texture{};
    sf::Sprite sprite{};
    sf::Font titlefont{};
    sf::Font font{};
    bool active = false;

    sf::Text titletext{};
    sf::Text title{};
    sf::Text info{};
    sf::Text valueText{};
    sf::RectangleShape track;
    sf::CircleShape knob{(10.f)};
};

