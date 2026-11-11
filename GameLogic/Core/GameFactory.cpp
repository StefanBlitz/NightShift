#include "../API/GameFactory.h"

#include "EventDispatcher.h"
#include "Game.h"
#include "GameConfig.h"
#include "PlaceholderAnimatronicSystem.h"

namespace nightshift {

std::unique_ptr<IGame> createGame(std::shared_ptr<ITimeSource> timeSource,
                                  std::shared_ptr<IRandomSource> randomSource) {
    const GameConfig config;
    auto dispatcher = std::make_shared<EventDispatcher>();

    // TODO: când Vlad termină, înlocuiește linia de mai jos cu sistemul lui, de ex.:
    //   auto animatronics = createAnimatronicSystem(config, randomSource, dispatcher);
    // și șterge PlaceholderAnimatronicSystem.h.
    (void)randomSource;
    std::unique_ptr<IAnimatronicSystem> animatronics(new PlaceholderAnimatronicSystem());

    return std::unique_ptr<IGame>(
        new Game(config, std::move(timeSource), dispatcher, std::move(animatronics)));
}

} // namespace nightshift
