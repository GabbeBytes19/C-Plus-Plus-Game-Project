#include "soundmanager.h"

SoundManager::SoundManager()
    :m_volume(100.f)
{
    m_music.setVolume(m_volume);
}

void SoundManager::addTrack(const std::string& id, const std::string& filename)
{
    m_tracks[id] = filename;
}

void SoundManager::playTrack(const std::string& id, bool loop)
{
    auto it = m_tracks.find(id); 
    if ( it == m_tracks.end())
    {
        std::cerr << "Kunde inte hitta musikspår med id: " << id << '\n'; 
        return;
    }

    if(!m_music.openFromFile(it->second))
    {
        std::cerr << "Kunde inte öppna musikfil: " << it->second << '\n'; 
        return;
    }
    std::cout << "Lyckades öppna musikfil: " << it->second<<'\n';

    m_music.setLoop(loop); 
    m_music.setVolume(m_volume); 
    m_music.play();    

}

void SoundManager::stop()
{
    m_music.stop();
}

void SoundManager::setVolume(float volume)
{
    m_volume = std::clamp(volume, 0.f, 100.f);
    m_music.setVolume(m_volume);
}
float SoundManager::getVolume() const
{
    return m_volume;
}

