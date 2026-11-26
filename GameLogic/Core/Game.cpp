#include "pch.h"
#include "Game.h"

#include <algorithm>
#include <utility>

#include "Aggressiveness.h"
#include "GameConfig.h"

namespace
{
    constexpr int firstNight = 1;

    ERoom doorRoomOf(ESide side)
    {
        return side == ESide::Left ? ERoom::LeftDoor : ERoom::RightDoor;
    }
}

Game::Game(std::unique_ptr<IAnimatronicSystem> animatronics)
    : powerSupply_(observers_)
    , office_(observers_, powerSupply_)
    , animatronics_(std::move(animatronics))
{
}

void Game::addObserver(const std::shared_ptr<IGameObserver>& observer)
{
    observers_.add(observer);
}

void Game::removeObserver(const std::shared_ptr<IGameObserver>& observer)
{
    observers_.remove(observer);
}

void Game::startNewGame()
{
    if (canStartNight())
    {
        startNight(firstNight);
    }
}

void Game::continueGame()
{
    if (canContinue())
    {
        startNight(*nightToContinue_);
    }
}

void Game::pause()
{
    changeState(EGameState::Paused);
}

void Game::resume()
{
    if (getState() == EGameState::Paused)
    {
        changeState(EGameState::Playing);
    }
}

void Game::returnToMenu()
{
    changeState(EGameState::MainMenu);
}

void Game::update(double deltaSeconds)
{
    double remainingSeconds = deltaSeconds;
    while (isPlaying() && remainingSeconds > 0.0)
    {
        const double stepSeconds = std::min(remainingSeconds, GameConfig::maxUpdateStepSeconds);
        advance(stepSeconds);
        remainingSeconds -= stepSeconds;
    }
}

void Game::toggleDoor(ESide side)
{
    if (isPlaying())
    {
        office_.toggleDoor(side);
    }
}

void Game::toggleLight(ESide side)
{
    if (isPlaying())
    {
        office_.toggleLight(side);
    }
}

void Game::toggleMonitor()
{
    if (isPlaying())
    {
        office_.toggleMonitor();
    }
}

void Game::selectCamera(ECamera camera)
{
    if (isPlaying())
    {
        office_.selectCamera(camera);
    }
}

EGameState Game::getState() const
{
    return stateMachine_.getState();
}

bool Game::canContinue() const
{
    return canStartNight() && nightToContinue_.has_value();
}

int Game::getNight() const
{
    return night_;
}

int Game::getHour() const
{
    return clock_.getHour();
}

int Game::getPowerPercent() const
{
    return powerSupply_.getPercent();
}

bool Game::isPowerOut() const
{
    return powerSupply_.isOut();
}

EDoorState Game::getDoorState(ESide side) const
{
    return office_.getDoorState(side);
}

ELightState Game::getLightState(ESide side) const
{
    return office_.getLightState(side);
}

EMonitorState Game::getMonitorState() const
{
    return office_.getMonitorState();
}

ECamera Game::getSelectedCamera() const
{
    return office_.getSelectedCamera();
}

std::vector<EAnimatronicType> Game::getAnimatronicsOnCamera(ECamera camera) const
{
    return animatronics_->getAnimatronicsOn(camera);
}

std::vector<EAnimatronicType> Game::getAnimatronicsSeenAtDoor(ESide side) const
{
    if (office_.getLightState(side) == ELightState::Off)
    {
        return {};
    }
    return animatronics_->getAnimatronicsIn(doorRoomOf(side));
}

void Game::onAnimatronicMoved(EAnimatronicType type, ERoom from, ERoom to)
{
    observers_.notify(&IGameObserver::onAnimatronicMoved, type, from, to);
}

bool Game::isPlaying() const
{
    return getState() == EGameState::Playing;
}

bool Game::canStartNight() const
{
    return getState() != EGameState::Paused && stateMachine_.canTransitionTo(EGameState::Playing);
}

void Game::startNight(int night)
{
    night_ = night;
    nightToContinue_ = night;
    resetNight();
    changeState(EGameState::Playing);
    observers_.notify(&IGameObserver::onNightStarted, night_);
}

void Game::resetNight()
{
    powerSupply_.reset();
    office_.reset();
    animatronics_->startNight();

    const int previousHour = clock_.getHour();
    clock_.reset();
    if (clock_.getHour() != previousHour)
    {
        observers_.notify(&IGameObserver::onHourChanged, clock_.getHour());
    }
}

void Game::advance(double stepSeconds)
{
    advancePower(stepSeconds);
    advanceClock(stepSeconds);
    if (clock_.isNightOver())
    {
        winNight();
        return;
    }
    advanceAnimatronics(stepSeconds);
}

void Game::advancePower(double stepSeconds)
{
    powerSupply_.consume(stepSeconds, office_.getPowerUsagePercentPerSecond());
    if (powerSupply_.isOut())
    {
        office_.switchEverythingOff();
    }
}

void Game::advanceClock(double stepSeconds)
{
    if (clock_.advance(stepSeconds) > 0)
    {
        observers_.notify(&IGameObserver::onHourChanged, clock_.getHour());
    }
}

void Game::advanceAnimatronics(double stepSeconds)
{
    const std::optional<EAnimatronicType> attacker = animatronics_->update(stepSeconds, takeOfficeSnapshot(), *this);
    if (attacker.has_value())
    {
        observers_.notify(&IGameObserver::onAnimatronicAttacked, *attacker);
        changeState(EGameState::GameOver);
    }
}

void Game::winNight()
{
    if (night_ == GameConfig::nightCount)
    {
        nightToContinue_.reset();
        changeState(EGameState::GameWon);
    }
    else
    {
        nightToContinue_ = night_ + 1;
        changeState(EGameState::NightWon);
    }
}

void Game::changeState(EGameState nextState)
{
    if (stateMachine_.transitionTo(nextState))
    {
        observers_.notify(&IGameObserver::onGameStateChanged, nextState);
    }
}

OfficeSnapshot Game::takeOfficeSnapshot() const
{
    OfficeSnapshot snapshot;
    snapshot.aggressivenessPercent = calculateAggressivenessPercent(night_, clock_.getHour());
    snapshot.leftDoor = office_.getDoorState(ESide::Left);
    snapshot.rightDoor = office_.getDoorState(ESide::Right);
    snapshot.watchedCamera = office_.getWatchedCamera();
    snapshot.isPowerOut = powerSupply_.isOut();
    return snapshot;
}
