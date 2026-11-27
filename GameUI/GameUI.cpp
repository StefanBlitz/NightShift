#include <iostream>

#include <SFML/Graphics.hpp>

#include "ResourceManager.h"

int main()
{
    try
    {
        ResourceManager resources("Assets");

        sf::RenderWindow window(sf::VideoMode({ 1280u, 720u }), "NightShift");
        window.setFramerateLimit(60);

        sf::Text title(resources.getFont("VT323-Regular.ttf"), "NIGHT SHIFT", 96);
        title.setFillColor(sf::Color::White);
        title.setPosition({ 440.f, 280.f });

        while (window.isOpen())
        {
            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }
            }

            window.clear(sf::Color::Black);
            window.draw(title);
            window.display();
        }
    }
    catch (const sf::Exception& error)
    {
        std::cerr << "Eroare la incarcarea resurselor: " << error.what() << '\n';
        return 1;
    }
}