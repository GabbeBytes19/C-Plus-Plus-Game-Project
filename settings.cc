#include "settings.h"
#include <limits>
#include <algorithm>

Settings::Settings(SoundManager& sm)
    :volume{100}, soundManager{sm}
{
    soundManager.setVolume(static_cast<float>(volume));
}

void Settings::set_volume()
{
    std::cout << "Ange volym: ";
    int newVolume{};
    if(!(std::cin >> newVolume))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Ogiltig inmatning, behålller volym: " << volume <<std::endl;
        return;
    }
    newVolume = std::clamp(newVolume, 0, 100);
    volume = newVolume;

    soundManager.setVolume(static_cast<float>(volume));
    std::cout << "Volym satt till: " << volume << std::endl;
}

SoundManager& Settings::getSoundManager()
{
    return soundManager;
}

int Settings:: getVolume() const
{
    return volume;
}