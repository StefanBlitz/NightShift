#include <iostream>

#include <SFML/Graphics.hpp>

#include "MenuScreen.h"
#include "ResourceManager.h"

int main()
{
    try
    {
        ResourceManager resources("Assets");

        sf::RenderWindow window(sf::VideoMode({ 1280u, 720u }), "NightShift",
            sf::Style::Titlebar | sf::Style::Close);
        window.setFramerateLimit(60);

        MenuActions actions;
        actions.newNight = [] { std::cout << "Noapte noua\n"; };
        actions.continueNight = [] { std::cout << "Continua\n"; };
        actions.settings = [] { std::cout << "Setari\n"; };
        actions.exit = [&window] { window.close(); };

        MenuScreen menu(resources.getFont("VT323-Regular.ttf"), std::move(actions));
        menu.setContinueEnabled(false); // mai tarziu: game->canContinue()

        IScreen& currentScreen = menu;
        sf::Clock clock;

        while (window.isOpen())
        {
            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }
                else
                {
                    currentScreen.handleEvent(*event);
                }
            }

            currentScreen.update(clock.restart().asSeconds());

            window.clear(sf::Color::Black);
            currentScreen.draw(window);
            window.display();
        }
    }
    catch (const sf::Exception& error)
    {
        std::cerr << "Eroare la incarcarea resurselor: " << error.what() << '\n';
        return 1;
    }
}