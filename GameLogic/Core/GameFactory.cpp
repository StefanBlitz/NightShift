#include "../API/GameFactory.h"

#include "EventDispatcher.h"
#include "Game.h"
#include "GameConfig.h"
#include "Office.h"
#include "PlaceholderAnimatronicSystem.h"

namespace nightshift {

std::unique_ptr<IGame> createGame(std::shared_ptr<ITimeSource> timeSource,
                                  std::shared_ptr<IRandomGenerator> randomGenerator) {
    const GameConfig config;
    auto dispatcher = std::make_shared<EventDispatcher>();
    auto office = std::make_shared<Office>();

    // TODO: când Vlad termină, înlocuiește linia de mai jos cu sistemul lui, de ex.:
    //   auto animatronics = createAnimatronicSystem(config, randomGenerator, office, dispatcher);
    // (office se dă ca std::shared_ptr<IOfficeState>, dispatcher ca std::shared_ptr<IGameEventNotifier>)
    // și șterge PlaceholderAnimatronicSystem.h.
    (void)randomGenerator;
    std::unique_ptr<IAnimatronicSystem> animatronics(new PlaceholderAnimatronicSystem());

    return std::unique_ptr<IGame>(
        new Game(config, std::move(timeSource), dispatcher, office, std::move(animatronics)));
}

} // namespace nightshift
