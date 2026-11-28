#include <iostream>

#include <SFML/Graphics.hpp>

#include "MenuScreen.h"
#include "ResourceManager.h"
#include "SettingsScreen.h"

enum class EUiScreen
{
    Menu,
    Settings
};

int main()
{
    try
    {
        ResourceManager resources("Assets");

        sf::RenderWindow window(sf::VideoMode({ 1280u, 720u }), "NightShift",
            sf::Style::Titlebar | sf::Style::Close);
        window.setFramerateLimit(60);

        EUiScreen activeScreen = EUiScreen::Menu;
        const sf::Font& font = resources.getFont("VT323-Regular.ttf");

        MenuActions actions;
        actions.newNight = [] { std::cout << "Noapte noua\n"; };
        actions.continueNight = [] { std::cout << "Continua\n"; };
        actions.settings = [&activeScreen] { activeScreen = EUiScreen::Settings; };
        actions.exit = [&window] { window.close(); };

        MenuScreen menu(font, std::move(actions));
        menu.setContinueEnabled(false);

        SettingsScreen settings(font, [&activeScreen] { activeScreen = EUiScreen::Menu; });

        auto currentScreen = [&]() -> IScreen&
            {
                if (activeScreen == EUiScreen::Settings)
                {
                    return settings;
                }
                return menu;
            };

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
                    currentScreen().handleEvent(*event);
                }
            }

            currentScreen().update(clock.restart().asSeconds());

            window.clear(sf::Color::Black);
            currentScreen().draw(window);
            window.display();
        }
    }
    catch (const sf::Exception& error)
    {
        std::cerr << "Eroare la incarcarea resurselor: " << error.what() << '\n';
        return 1;
    }
}