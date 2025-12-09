#pragma once
#include "soundmanager.h"
#include <algorithm>
#include <iostream>
class Settings
{
public:
    Settings(SoundManager& sm); // vill ta in och hantera stdinstl. för volym
    //kanske smidigare att State tar in och skickar referns? 
    void set_volume();
    SoundManager& getSoundManager();
    int getVolume() const;

private:
    int volume{};
    SoundManager& soundManager;
};

