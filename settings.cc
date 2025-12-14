#include "settings.h"
#include <limits>
#include <algorithm>

Settings::Settings(SoundManager& sm)
    :volume(static_cast<int>(sm.getVolume())), soundManager(sm)
{
   // soundManager.setVolume(static_cast<float>(volume));
}

void Settings::set_volume_sfml(sf::RenderWindow& window)
{
    sf::Font font;
    if (!font.loadFromFile("images/font.ttf")) // byt till din font
        return;

    //Sparar nuvarande volym så man kan ångra med esc
    int originalVolume = volume;
    //ser till att volym ligger mellan 0 och 100
    volume = std::clamp(volume, 0, 100);
    soundManager.setVolume(static_cast<float>(volume));

    //Variabel som håller koll på om vi reglerar ljduet
    bool dragging = false;

    //Ritar text
    sf::Text title("Set volume", font, 28);
    sf::Text info("Drag the slider / Left/right. Enter=OK  Esc=Cancel", font, 16);
    sf::Text valueText("", font, 20);

    sf::RectangleShape track; //track = själva baren/linjen
    sf::CircleShape knob(10.f); //knob = cirkeln man drar i
    knob.setOrigin(10.f, 10.f);

    //Hjälpfunktion
    //Körs i början, om fönstrets strl ändras och efter volumändring (så knob hamnar rätt)
    auto applyLayout = [&]()
    {
        //Läser fönstrets strl
        const auto ws = window.getSize();
        const float W = static_cast<float>(ws.x);
        const float H = static_cast<float>(ws.y);

        //Justerar size på slider-spåret
        const float trackW = std::max(260.f, W * 0.70f);
        const float trackH = 6.f;
        const float trackX = (W - trackW) * 0.5f;
        const float trackY = H * 0.60f;

        track.setSize(sf::Vector2f(trackW, trackH));
        track.setPosition(trackX, trackY);

        //Placerar texter map windowSize
        title.setPosition(trackX, H * 0.18f);
        info.setPosition(trackX, H * 0.30f);
        valueText.setPosition(trackX, H * 0.72f);

        float t = std::clamp(volume, 0, 100) / 100.f;
        knob.setPosition(trackX + t * trackW, trackY + trackH * 0.5f);
    };

    //kör layout en gång innan justering
    applyLayout();

    while (window.isOpen())
    {
        sf::Event e{};
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();

            if (e.type == sf::Event::Resized)
                applyLayout();

            if (e.type == sf::Event::KeyPressed)
            {
                if (e.key.code == sf::Keyboard::Escape)
                {
                    volume = originalVolume;
                    soundManager.setVolume(static_cast<float>(volume));
                    return;
                }
                if (e.key.code == sf::Keyboard::Enter)
                {
                    return;
                }
                if (e.key.code == sf::Keyboard::Left)
                {
                    volume = std::max(0, volume - 1);
                    soundManager.setVolume(static_cast<float>(volume));
                    applyLayout();
                }
                if (e.key.code == sf::Keyboard::Right)
                {
                    volume = std::min(100, volume + 1);
                    soundManager.setVolume(static_cast<float>(volume));
                    applyLayout();
                }
            }
        }

        valueText.setString("Volym: " + std::to_string(volume) + " %");

        window.clear(sf::Color(30, 30, 30));
        window.draw(title);
        window.draw(info);
        window.draw(track);
        window.draw(knob);
        window.draw(valueText);
        window.display();
    }
}

/*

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
    */

SoundManager& Settings::getSoundManager()
{
    return soundManager;
}

int Settings:: getVolume() const
{
    return volume;
}