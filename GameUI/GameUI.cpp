#include <iostream>

#include <SFML/Graphics.hpp>
#include <memory>

#include "GameFactory.h"

#include "AudioPlayer.h"
#include "CameraScreen.h"
#include "Hud.h"
#include "JumpscareScreen.h"
#include "MenuScreen.h"
#include "MessageScreen.h"
#include "OfficeScreen.h"
#include "ResourceManager.h"
#include "SettingsScreen.h"
#include "UiGameObserver.h"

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

        // --- game ---
        std::unique_ptr<IGame> game = createGame();

        // --- navigation ---

        EUiScreen activeScreen = EUiScreen::Menu;
        EUiScreen screenBeforePause = EUiScreen::Office;

        auto isInNight = [&activeScreen]
            {
                return activeScreen == EUiScreen::Office || activeScreen == EUiScreen::Cameras;
            };
        auto goToMenu = [&activeScreen] { activeScreen = EUiScreen::Menu; };

        // --- menu screens ---

        MenuActions menuActions;
        menuActions.newNight = [&] { game->startNewGame(); activeScreen = EUiScreen::Office; };
        menuActions.continueNight = [&] { game->continueGame(); activeScreen = EUiScreen::Office; };
        menuActions.settings = [&activeScreen] { activeScreen = EUiScreen::Settings; };
        menuActions.exit = [&window] { window.close(); };

        MenuScreen menu(font, std::move(menuActions));

        SettingsScreen settings(font, false,
            [&window](bool fullscreen) { applyWindowMode(window, fullscreen); },
            goToMenu);

        // --- night screens ---

        Hud hud(font);

        

        OfficeActions officeActions;
        officeActions.toggleDoor = [&game](ESide side) { game->toggleDoor(side); };
        officeActions.toggleLight = [&game](ESide side) { game->toggleLight(side); };
        officeActions.toggleMonitor = [&game] { game->toggleMonitor(); };

        OfficeScreen office(font, std::move(officeActions));

        CameraScreen cameras(font,
            [&game](ECamera camera) { game->selectCamera(camera); },
            [&game] { game->toggleMonitor(); });

        auto observer = std::make_shared<UiGameObserver>(*game, hud, office, cameras,
            [&activeScreen](EMonitorState state)
            {
                activeScreen = state == EMonitorState::Open ? EUiScreen::Cameras : EUiScreen::Office;
            });
        game->addObserver(observer);

        


        MessageScreen pause(font, "PAUSED", "", {
            { "Resume", [&] { game->resume(); activeScreen = screenBeforePause; } },
            { "Main Menu", [&] { game->returnToMenu(); activeScreen = EUiScreen::Menu; } } });

        MessageScreen gameOver(font, "GAME OVER", "You didn't make it", {
            { "Main Menu", goToMenu } });

        MessageScreen nightWon(font, "6 AM", "Night completed", {
            { "Next Night", [&activeScreen] { activeScreen = EUiScreen::Office; } },
            { "Main Menu", goToMenu } });

        MessageScreen gameWon(font, "YOU SURVIVED", "All nights completed", {
            { "Main Menu", goToMenu } });

        JumpscareScreen jumpscare(font, [&activeScreen] { activeScreen = EUiScreen::GameOver; });

        // --- active screen loop ---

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

        // --- main loop --0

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
                    game->pause();
                    screenBeforePause = activeScreen;
                    activeScreen = EUiScreen::Paused;
                }
                // temp keys for testing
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

            // music
            if (activeScreen == EUiScreen::Menu || activeScreen == EUiScreen::Settings)
            {
                audio.playMusic("main_menu.mp3");
            }
            else
            {
                audio.stopMusic();
            }

            // updt
            const double deltaSeconds = clock.restart().asSeconds();
            game->update(deltaSeconds);
            currentScreen().update(deltaSeconds);
            menu.setContinueEnabled(game->canContinue());

            // draw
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