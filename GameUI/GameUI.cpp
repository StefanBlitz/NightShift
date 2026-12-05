#include <iostream>
#include <memory>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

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
#include "UiHelpers.h"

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
        window.setView(sf::View(sf::FloatRect({ 0.f, 0.f }, screenSize)));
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
        // --- resources and window ---

        ResourceManager resources("Assets");
        AudioPlayer audio("Assets");
        const sf::Font& font = resources.getFont("VT323-Regular.ttf");

        sf::RenderWindow window;
        applyWindowMode(window, false);

        // --- game logic ---

        std::unique_ptr<IGame> game = createGame();

        // --- navigation ---

        EUiScreen activeScreen = EUiScreen::Menu;

        auto isInNight = [&activeScreen]
            {
                return activeScreen == EUiScreen::Office || activeScreen == EUiScreen::Cameras;
            };
        auto goToMenu = [&activeScreen] { activeScreen = EUiScreen::Menu; };
        auto returnToMenu = [&game] { game->returnToMenu(); };

        // --- menu screens ---

        MenuActions menuActions;
        menuActions.newNight = [&game] { game->startNewGame(); };
        menuActions.continueNight = [&game] { game->continueGame(); };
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

        OfficeBackground officeBackground{
            resources.getTexture("office_bg.png"),
            resources.getTexture("office_left_light.png"),
            resources.getTexture("office_right_light.png"),
            resources.getTexture("door_left.png"),
            resources.getTexture("door_right.png"),
            resources.getTexture("office_darkness.png"),
            resources.getTexture("at_door_frank.png"),
            resources.getTexture("at_door_bart.png"),
            resources.getTexture("at_door_chiki.png"),
            resources.getTexture("at_door_ferret.png") };

        OfficeScreen office(font, officeBackground, std::move(officeActions));

        CameraScreen cameras(font,
            [&game](ECamera camera) { game->selectCamera(camera); },
            [&game] { game->toggleMonitor(); });

        // --- message screens ---

        MessageScreen pause(font, "PAUSED", "", {
            { "Resume", [&game] { game->resume(); } },
            { "Main Menu", returnToMenu } });

        MessageScreen gameOver(font, "GAME OVER", "You didn't make it", {
            { "Main Menu", returnToMenu } });

        MessageScreen nightWon(font, "6 AM", "Night completed", {
            { "Next Night", [&game] { game->continueGame(); } },
            { "Main Menu", returnToMenu } });

        MessageScreen gameWon(font, "YOU SURVIVED", "All nights completed", {
            { "Main Menu", returnToMenu } });

        // --- jumpscare ---

        JumpscareScreen jumpscare(resources,
            [&]
            {
                audio.stopSounds();
                audio.playSound(resources.getSoundBuffer("static_sound.mp3"));
            },
            [&]
            {
                audio.stopSounds();
                activeScreen = EUiScreen::GameOver;
            });

        // --- observer ---

        ObserverCallbacks observerCallbacks;
        observerCallbacks.monitorChanged = [&activeScreen](EMonitorState state)
            {
                activeScreen = state == EMonitorState::Open ? EUiScreen::Cameras : EUiScreen::Office;
            };

        observerCallbacks.stateChanged = [&](EGameState state)
            {
                switch (state)
                {
                case EGameState::MainMenu:
                    activeScreen = EUiScreen::Menu;
                    break;
                case EGameState::Playing:
                    activeScreen = game->getMonitorState() == EMonitorState::Open ? EUiScreen::Cameras : EUiScreen::Office;
                    break;
                case EGameState::Paused:
                    activeScreen = EUiScreen::Paused;
                    break;
                case EGameState::NightWon:
                    nightWon.setSubtitle("Night " + std::to_string(game->getNight()) + " completed");
                    activeScreen = EUiScreen::NightWon;
                    break;
                case EGameState::GameWon:
                    activeScreen = EUiScreen::GameWon;
                    break;
                case EGameState::GameOver:
                    if (activeScreen != EUiScreen::Jumpscare)
                    {
                        activeScreen = EUiScreen::GameOver;
                    }
                    break;
                }
            };

        observerCallbacks.attacked = [&](EAnimatronicType type)
            {
                audio.playSound(resources.getSoundBuffer("jumpscare_sound.wav"));
                jumpscare.start(type);
                activeScreen = EUiScreen::Jumpscare;
            };

        observerCallbacks.playSound = [&](const std::string& fileName)
            {
                audio.playSound(resources.getSoundBuffer(fileName));
            };

        auto observer = std::make_shared<UiGameObserver>(*game, hud, office, cameras, std::move(observerCallbacks));
        game->addObserver(observer);

        // --- main loop ---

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

        sf::Clock clock;
        double gameSpeed = 1.0; // F1 x1, F2 x10, F3 x30

        while (window.isOpen())
        {
            // input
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
                }
#ifdef _DEBUG
                else if (key && key->code == sf::Keyboard::Key::F1)
                {
                    gameSpeed = 1.0;
                }
                else if (key && key->code == sf::Keyboard::Key::F2)
                {
                    gameSpeed = 10.0;
                }
                else if (key && key->code == sf::Keyboard::Key::F3)
                {
                    gameSpeed = 30.0;
                }
#endif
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
            else if (isInNight())
            {
                audio.playMusic("office_ambience.mp3");
            }
            else
            {
                audio.stopMusic();
            }

            // update
            const double deltaSeconds = clock.restart().asSeconds();
            game->update(deltaSeconds * gameSpeed);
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