#include "settings.h"
#include <limits>
#include <algorithm>

using namespace std;
Settings::Settings(SoundManager& sm)
    :volume(50), originalVolume(50), soundManager(sm)
{}
void Settings::setup_text(sf::Text& text, const sf::Font& font, const std::string& str, unsigned int charSize, sf::Color color)
{
    text.setFont(font);
    text.setString(str);
    text.setCharacterSize(charSize);
    text.setFillColor(color);
}
void Settings::center_origin_text(sf::Text& text)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
    bounds.top + bounds.height / 2.f);
}
void Settings::applyLayout(sf::RenderWindow& window)
    {
        if(!texture.loadFromFile("images/background.png"))
        {
            throw runtime_error("Kunde inte ladda bakgrund");
        }
        sprite.setTexture(texture);
        //Läser fönstrets strl
        const sf::Vector2u ws = window.getSize();
        const float W = static_cast<float>(ws.x);
        const float H = static_cast<float>(ws.y);

        sf::Vector2u texSize = texture.getSize();
        sprite.setScale(W / texSize.x, H / texSize.y);
        sprite.setPosition(0.f, 0.f);

        setup_text(titletext, titlefont, "SETTINGS", 72, sf::Color(255, 165, 0));
        titletext.setOutlineColor(sf::Color::Black);
        titletext.setOutlineThickness(3.f);
        center_origin_text(titletext);
        titletext.setPosition(W / 2.f, H*0.15f);
        
        //Justerar size på slider-spåret
        const float trackW = std::max(260.f, W * 0.70f);
        const float trackH = 6.f;
        const float trackX = (W - trackW) * 0.5f;
        const float trackY = H * 0.60f;

        track.setSize(sf::Vector2f(trackW, trackH));
        track.setPosition(trackX, trackY);

        //Placerar texter map windowSize
        title.setPosition(trackX, H * 0.18f);
        title.setFillColor(sf::Color::Black);
        info.setPosition(trackX, H * 0.30f);
        info.setFillColor(sf::Color::Black);
        valueText.setPosition(trackX, H * 0.72f);
        valueText.setFillColor(sf::Color::Black);
        valueText.setOutlineThickness(3.f);
        valueText.setOutlineColor(sf::Color::White);

        float t = std::clamp(volume, 0, 100) / 100.f;
        knob.setPosition(trackX + t * trackW, trackY + trackH * 0.5f);
    };

void Settings::open(sf::RenderWindow& window)
{
    if (!font.loadFromFile("images/font.ttf")) // byt till din font
    {
        throw runtime_error("Kunde inte ladda font");
    }
    if(!texture.loadFromFile("images/background.png"))
    {
        throw runtime_error("Kunde inte ladda bakgrund");
    }
    sprite.setTexture(texture);
    if(!titlefont.loadFromFile("images/titlefont.ttf"))
    {
        throw runtime_error("Kunnde inte ladda titelfont");
    }
    originalVolume = volume;
    //ser till att volym ligger mellan 0 och 100
    volume = std::clamp(volume, 0, 100);
    soundManager.setVolume(static_cast<float>(volume));
    setup_text(title, font, "Set volume", 28, sf::Color::Black);
    setup_text(info, font, "Change volume=Left/right. Enter=OK  Esc=Cancel", 20, sf::Color::Black);
    setup_text(valueText, font, "", 24, sf::Color::Black);

    knob.setOrigin(10.f, 10.f);
    track.setFillColor(sf::Color(173, 216, 230));
    knob.setFillColor(sf::Color::Blue);

    active = true;
    //kör layout en gång innan justering
    applyLayout(window);
}

void Settings::handle(sf::RenderWindow& window, const sf::Event& e)
{
    if(!active)
    {
        return;
    }
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Escape)
        {
            volume = originalVolume;
            soundManager.setVolume(static_cast<float>(volume));
            active = false;
        }
        if (e.key.code == sf::Keyboard::Enter)
        {
            active = false;
        }
        if (e.key.code == sf::Keyboard::Left)
        {
            volume = std::max(0, volume - 1);
            soundManager.setVolume(static_cast<float>(volume));
            applyLayout(window);
        }
        if (e.key.code == sf::Keyboard::Right)
        {
            volume = std::min(100, volume + 1);
            soundManager.setVolume(static_cast<float>(volume));
            applyLayout(window);
        }
    }
}
void Settings::render(sf::RenderWindow& window)
{
    if(!active)
    {
        return;
    }
    valueText.setString("Volym: " + std::to_string(volume) + " %");

    window.clear();
    window.draw(sprite);
    window.draw(titletext);
    window.draw(title);
    window.draw(info);
    window.draw(track);
    window.draw(knob);
    window.draw(valueText);
    window.display();
}

SoundManager& Settings::getSoundManager()
{
    return soundManager;
}

int Settings:: getVolume() const
{
    return volume;
}
bool Settings::isOpen() const
{
    return active;
}
