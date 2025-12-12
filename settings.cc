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

    int originalVolume = volume;
    volume = std::clamp(volume, 0, 100);
    soundManager.setVolume(static_cast<float>(volume));

    bool dragging = false;

    sf::Text title("Ange volym", font, 28);
    sf::Text info("Dra reglaget / Vanster-Hoger. Enter=OK  Esc=Avbryt", font, 16);
    sf::Text valueText("", font, 20);

    sf::RectangleShape track;
    sf::CircleShape knob(10.f);
    knob.setOrigin(10.f, 10.f);

    auto applyLayout = [&]()
    {
        const auto ws = window.getSize();
        const float W = static_cast<float>(ws.x);
        const float H = static_cast<float>(ws.y);

        const float trackW = std::max(260.f, W * 0.70f);
        const float trackH = 6.f;
        const float trackX = (W - trackW) * 0.5f;
        const float trackY = H * 0.60f;

        track.setSize(sf::Vector2f(trackW, trackH));          // <- Vector2f, inte { }
        track.setPosition(trackX, trackY);

        title.setPosition(trackX, H * 0.18f);
        info.setPosition(trackX, H * 0.30f);
        valueText.setPosition(trackX, H * 0.72f);

        float t = std::clamp(volume, 0, 100) / 100.f;
        knob.setPosition(trackX + t * trackW, trackY + trackH * 0.5f);
    };

    auto xToVolume = [&](float mouseX) -> int
    {
        const auto ws = window.getSize();
        const float W = static_cast<float>(ws.x);

        const float trackW = std::max(260.f, W * 0.70f);
        const float trackX = (W - trackW) * 0.5f;

        float t = (mouseX - trackX) / trackW;
        t = std::clamp(t, 0.f, 1.f);
        return static_cast<int>(t * 100.f + 0.5f);
    };

    applyLayout();

    // OBS: blockerande loop (enkel “popup” inne i samma window)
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

            if (e.type == sf::Event::MouseButtonPressed &&
                e.mouseButton.button == sf::Mouse::Left)
            {
                dragging = true;
                volume = xToVolume(static_cast<float>(e.mouseButton.x));
                soundManager.setVolume(static_cast<float>(volume));
                applyLayout();
            }

            if (e.type == sf::Event::MouseButtonReleased &&
                e.mouseButton.button == sf::Mouse::Left)
                dragging = false;

            if (e.type == sf::Event::MouseMoved && dragging)
            {
                volume = xToVolume(static_cast<float>(e.mouseMove.x));
                soundManager.setVolume(static_cast<float>(volume));
                applyLayout();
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