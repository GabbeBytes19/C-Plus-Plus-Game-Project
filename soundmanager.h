#ifndef SOUNDMANAGER_H 
#define SOUNDMANAGER_H 

#pragma once 
#include <SFML/Audio.hpp>
#include <map> 
#include <string>
#include <algorithm> 
#include <iostream>

class SoundManager
{
    public: 
        SoundManager(); 
        ~SoundManager() = default; 

        void addTrack(const std::string& id, const std::string& filename); 
        void playTrack(const std::string& id, bool loop = true); 
        void stop();
        void setVolume(float volume);
        float getVolume() const 
        { 
            return m_volume; 
        }
     

    private: 
        sf::Music m_music; 
        std::map<std::string, std::string> m_tracks; 
        float m_volume; 

}; 

#endif 

