#include <iostream>

#include <SFML/Graphics.hpp>

#include "MenuScreen.h"
#include "ResourceManager.h"
#include "SettingsScreen.h"
#include "OfficeScreen.h"
#include "CameraScreen.h"
#include "Hud.h"
#include "MessageScreen.h"
#include "JumpscareScreen.h"
#include "AudioPlayer.h"

enum class EUiScreen
{
    Menu,
    Settings, 
    Office,
    Cameras,
    Paused,
    GameOver,
    NightWon,
    GameWon,
    Jumpscare
};

namespace
{
    const sf::Vector2u designSize(1920u, 1080u);
    const sf::Vector2u windowSize(1280u, 720u);

    void applyWindowMode(sf::RenderWindow& window, bool fullscreen)
    {
        if (fullscreen)
        {
            window.create(sf::VideoMode::getDesktopMode(), "NightShift", sf::State::Fullscreen);
        }
        else
        {
            window.create(sf::VideoMode(windowSize), "NightShift", sf::Style::Titlebar | sf::Style::Close);
        }

        window.setFramerateLimit(60);
        window.setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(designSize))));
    }

    sf::Event toViewCoordinates(const sf::Event& event, const sf::RenderWindow& window)
    {
        auto toView = [&window](sf::Vector2i pixel) { return sf::Vector2i(window.mapPixelToCoords(pixel)); };

        if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
        {
            return sf::Event::MouseMoved{ toView(moved->position) };
        }
        if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
        {
            return sf::Event::MouseButtonPressed{ pressed->button, toView(pressed->position) };
        }
        return event;
    }
}

int main()
{
    try
    {
        ResourceManager resources("Assets");
        AudioPlayer audio("Assets");

        sf::RenderWindow window;
        applyWindowMode(window, false);

        EUiScreen activeScreen = EUiScreen::Menu;

        EUiScreen screenBeforePause = EUiScreen::Office;
        auto isInNight = [&activeScreen]
            {
                return activeScreen == EUiScreen::Office || activeScreen == EUiScreen::Cameras;
            };

        const sf::Font& font = resources.getFont("VT323-Regular.ttf");
        Hud hud(font);

        MenuActions actions;
        actions.newNight = [&activeScreen] { activeScreen = EUiScreen::Office; };
        actions.continueNight = [] { std::cout << "Continua\n"; };
        actions.settings = [&activeScreen] { activeScreen = EUiScreen::Settings; };
        actions.exit = [&window] { window.close(); };

        MenuScreen menu(font, std::move(actions));
        menu.setContinueEnabled(false);

        SettingsScreen settings(font, false,
            [&window](bool fullscreen) { applyWindowMode(window, fullscreen); },
            [&activeScreen] { activeScreen = EUiScreen::Menu; });

        OfficeActions officeActions;
        officeActions.toggleDoor = [](ESide side) { std::cout << "Door " << (side == ESide::Left ? "left" : "right") << '\n'; };
        officeActions.toggleLight = [](ESide side) { std::cout << "Light " << (side == ESide::Left ? "left" : "right") << '\n'; };
        officeActions.toggleMonitor = [&activeScreen] { activeScreen = EUiScreen::Cameras; };
        
        OfficeScreen office(font, std::move(officeActions));
        
        CameraScreen cameras(font,
            [](ECamera camera) { std::cout << "Camera " << static_cast<int>(camera) + 1 << '\n'; },
            [&activeScreen] { activeScreen = EUiScreen::Office; });

        MessageScreen pause(font, "PAUSED", "", {
    { "Resume", [&] { activeScreen = screenBeforePause; } },
    { "Main Menu", [&activeScreen] { activeScreen = EUiScreen::Menu; } } });

        auto goToMenu = [&activeScreen] { activeScreen = EUiScreen::Menu; };

        MessageScreen gameOver(font, "GAME OVER", "You didn't make it", {
            { "Main Menu", goToMenu } });

        MessageScreen nightWon(font, "6 AM", "Night completed", {
            { "Next Night", [&activeScreen] { activeScreen = EUiScreen::Office; } },
            { "Main Menu", goToMenu } });

        MessageScreen gameWon(font, "YOU SURVIVED", "All nights completed", {
            { "Main Menu", goToMenu } });

        JumpscareScreen jumpscare(font, [&activeScreen] { activeScreen = EUiScreen::GameOver; });

        auto currentScreen = [&]() -> IScreen&
            {
                switch (activeScreen)
                {
                case EUiScreen::Settings: return settings;
                case EUiScreen::Office:   return office;
                case EUiScreen::Cameras:  return cameras;
                case EUiScreen::Paused:   return pause;
                case EUiScreen::GameOver: return gameOver;
                case EUiScreen::NightWon: return nightWon;
                case EUiScreen::GameWon:  return gameWon;
                case EUiScreen::Jumpscare: return jumpscare;
                case EUiScreen::Menu:     break;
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
                else if (const auto* key = event->getIf<sf::Event::KeyPressed>();
                    key && key->code == sf::Keyboard::Key::Escape && isInNight())
                {
                    screenBeforePause = activeScreen;
                    activeScreen = EUiScreen::Paused;
                }
                // TEMP
                else if (const auto* debugKey = event->getIf<sf::Event::KeyPressed>();
                    debugKey && debugKey->code == sf::Keyboard::Key::F1)
                {
                    activeScreen = EUiScreen::GameOver;
                }
                else if (const auto* debugKey = event->getIf<sf::Event::KeyPressed>();
                    debugKey && debugKey->code == sf::Keyboard::Key::F2)
                {
                    activeScreen = EUiScreen::NightWon;
                }
                else if (const auto* debugKey = event->getIf<sf::Event::KeyPressed>();
                    debugKey && debugKey->code == sf::Keyboard::Key::F3)
                {
                    activeScreen = EUiScreen::GameWon;

                }
                else if (const auto* debugKey = event->getIf<sf::Event::KeyPressed>();
                    debugKey && debugKey->code == sf::Keyboard::Key::F4)
                {
                    jumpscare.start(EAnimatronicType::Frank);
                    activeScreen = EUiScreen::Jumpscare;
                }
                else
                {
                    currentScreen().handleEvent(toViewCoordinates(*event, window));
                }
            }
            if (activeScreen == EUiScreen::Menu || activeScreen == EUiScreen::Settings)
            {
                audio.playMusic("main_menu.mp3");
            }
            else
            {
                audio.stopMusic();
            }

            currentScreen().update(clock.restart().asSeconds());

            window.clear(sf::Color::Black);
            currentScreen().draw(window);
            if (activeScreen == EUiScreen::Office || activeScreen == EUiScreen::Cameras)
            {
                if (isInNight())
                {
                    hud.draw(window);
                }
            }
            window.display();
        }
    }
    catch (const sf::Exception& error)
    {
        std::cerr << "Eroare la incarcarea resurselor: " << error.what() << '\n';
        return 1;
    }
}