#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1280u, 720u }), "NightShift");
    window.setFramerateLimit(60);
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        const double deltaSeconds = clock.restart().asSeconds();
        (void)deltaSeconds; 

        window.clear(sf::Color::Black);
        window.display();
    }
}