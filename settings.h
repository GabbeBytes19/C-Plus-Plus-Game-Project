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
    void applyLayout(sf::RenderWindow& window, sf::RectangleShape& track,
                    sf::CircleShape& knob, sf::Text& title, sf::Text& info, sf::Text& valueText);
    void set_volume_sfml(sf::RenderWindow& window);
    SoundManager& getSoundManager();
    int getVolume() const;

private:
    int volume = 100;
    SoundManager& soundManager;
};

