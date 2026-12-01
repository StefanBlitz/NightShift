#include <iostream>

#include <SFML/Graphics.hpp>

#include "AudioPlayer.h"
#include "CameraScreen.h"
#include "Hud.h"
#include "JumpscareScreen.h"
#include "MenuScreen.h"
#include "MessageScreen.h"
#include "OfficeScreen.h"
#include "ResourceManager.h"
#include "SettingsScreen.h"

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
    // --- window ---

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

    // Converts mouse positions from screen pixels to the 1920x1080 design coordinates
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
        // --- resources ---

        ResourceManager resources("Assets");
        AudioPlayer audio("Assets");
        const sf::Font& font = resources.getFont("VT323-Regular.ttf");

        sf::RenderWindow window;
        applyWindowMode(window, false);

        // ---------- Navigation state ----------

        EUiScreen activeScreen = EUiScreen::Menu;
        EUiScreen screenBeforePause = EUiScreen::Office;

        auto isInNight = [&activeScreen]
            {
                return activeScreen == EUiScreen::Office || activeScreen == EUiScreen::Cameras;
            };
        auto goToMenu = [&activeScreen] { activeScreen = EUiScreen::Menu; };

        // ---------- Menu screens ----------

        MenuActions menuActions;
        menuActions.newNight = [&activeScreen] { activeScreen = EUiScreen::Office; };
        menuActions.continueNight = [] { std::cout << "Continue\n"; };
        menuActions.settings = [&activeScreen] { activeScreen = EUiScreen::Settings; };
        menuActions.exit = [&window] { window.close(); };

        MenuScreen menu(font, std::move(menuActions));
        menu.setContinueEnabled(false);

        SettingsScreen settings(font, false,
            [&window](bool fullscreen) { applyWindowMode(window, fullscreen); },
            goToMenu);

        // ---------- Night screens ----------

        Hud hud(font);

        OfficeActions officeActions;
        officeActions.toggleDoor = [](ESide side) { std::cout << "Door " << (side == ESide::Left ? "left" : "right") << '\n'; };
        officeActions.toggleLight = [](ESide side) { std::cout << "Light " << (side == ESide::Left ? "left" : "right") << '\n'; };
        officeActions.toggleMonitor = [&activeScreen] { activeScreen = EUiScreen::Cameras; };

        OfficeScreen office(font, std::move(officeActions));

        CameraScreen cameras(font,
            [](ECamera camera) { std::cout << "Camera " << static_cast<int>(camera) + 1 << '\n'; },
            [&activeScreen] { activeScreen = EUiScreen::Office; });

        // ---------- Pause and end screens ----------

        MessageScreen pause(font, "PAUSED", "", {
            { "Resume", [&] { activeScreen = screenBeforePause; } },
            { "Main Menu", goToMenu } });

        MessageScreen gameOver(font, "GAME OVER", "You didn't make it", {
            { "Main Menu", goToMenu } });

        MessageScreen nightWon(font, "6 AM", "Night completed", {
            { "Next Night", [&activeScreen] { activeScreen = EUiScreen::Office; } },
            { "Main Menu", goToMenu } });

        MessageScreen gameWon(font, "YOU SURVIVED", "All nights completed", {
            { "Main Menu", goToMenu } });

        JumpscareScreen jumpscare(font, [&activeScreen] { activeScreen = EUiScreen::GameOver; });

        // ---------- Active screen lookup ----------

        auto currentScreen = [&]() -> IScreen&
            {
                switch (activeScreen)
                {
                case EUiScreen::Settings:  return settings;
                case EUiScreen::Office:    return office;
                case EUiScreen::Cameras:   return cameras;
                case EUiScreen::Paused:    return pause;
                case EUiScreen::GameOver:  return gameOver;
                case EUiScreen::NightWon:  return nightWon;
                case EUiScreen::GameWon:   return gameWon;
                case EUiScreen::Jumpscare: return jumpscare;
                case EUiScreen::Menu:      break;
                }
                return menu;
            };

        // ---------- Main loop ----------

        sf::Clock clock;

        while (window.isOpen())
        {
            // Input
            while (const std::optional event = window.pollEvent())
            {
                const auto* key = event->getIf<sf::Event::KeyPressed>();

                if (event->is<sf::Event::Closed>())
                {
                    window.close();
                }
                else if (key && key->code == sf::Keyboard::Key::Escape && isInNight())
                {
                    screenBeforePause = activeScreen;
                    activeScreen = EUiScreen::Paused;
                }
                // TEMP: debug keys for testing screens without game logic
                else if (key && key->code == sf::Keyboard::Key::F1)
                {
                    activeScreen = EUiScreen::GameOver;
                }
                else if (key && key->code == sf::Keyboard::Key::F2)
                {
                    activeScreen = EUiScreen::NightWon;
                }
                else if (key && key->code == sf::Keyboard::Key::F3)
                {
                    activeScreen = EUiScreen::GameWon;
                }
                else if (key && key->code == sf::Keyboard::Key::F4)
                {
                    jumpscare.start(EAnimatronicType::Frank);
                    activeScreen = EUiScreen::Jumpscare;
                }
                else
                {
                    currentScreen().handleEvent(toViewCoordinates(*event, window));
                }
            }

            // Music
            if (activeScreen == EUiScreen::Menu || activeScreen == EUiScreen::Settings)
            {
                audio.playMusic("main_menu.mp3");
            }
            else
            {
                audio.stopMusic();
            }

            // Update
            currentScreen().update(clock.restart().asSeconds());

            // Draw
            window.clear(sf::Color::Black);
            currentScreen().draw(window);
            if (isInNight())
            {
                hud.draw(window);
            }
            window.display();
        }
    }
    catch (const sf::Exception& error)
    {
        std::cerr << "Error loading resources: " << error.what() << '\n';
        return 1;
    }
}