#include "Game.h"

#include <algorithm>

namespace nightshift {

Game::Game(const GameConfig& config,
           std::shared_ptr<ITimeSource> timeSource,
           std::shared_ptr<EventDispatcher> dispatcher,
           std::unique_ptr<IAnimatronicSystem> animatronics)
    : m_config(config),
      m_timeSource(std::move(timeSource)),
      m_dispatcher(std::move(dispatcher)),
      m_animatronics(std::move(animatronics)),
      m_clock(m_config),
      m_power(m_config) {}

// ---------------- Observatori ----------------

void Game::addObserver(std::shared_ptr<IGameObserver> observer) {
    m_dispatcher->addObserver(std::move(observer));
}

void Game::removeObserver(const std::shared_ptr<IGameObserver>& observer) {
    m_dispatcher->removeObserver(observer);
}

// ---------------- Fluxul jocului ----------------

void Game::startNewNight() {
    startNight(1);
}

void Game::continueNight() {
    startNight(m_unlockedNight);
}

void Game::pause() {
    changeState(GameState::Paused);
}

void Game::resume() {
    if (m_stateMachine.getState() == GameState::Paused) {
        // Timpul cât a stat pe pauză nu trebuie să conteze.
        m_timeSource->getDeltaSeconds();
        changeState(GameState::Playing);
    }
}

void Game::returnToMenu() {
    changeState(GameState::MainMenu);
}

void Game::startNight(int night) {
    if (!GameStateMachine::canTransition(m_stateMachine.getState(), GameState::Playing) ||
        m_stateMachine.getState() == GameState::Paused) {
        return;
    }
    m_currentNight = night;
    m_clock.reset();
    m_power.reset();
    m_office.reset();
    m_animatronics->reset(night);
    m_timeSource->getDeltaSeconds();  // ignoră timpul petrecut în meniu

    changeState(GameState::Playing);
    m_dispatcher->notify(&IGameObserver::onHourChanged, m_clock.getDisplayHour());
    m_dispatcher->notify(&IGameObserver::onPowerChanged, m_power.getPercent());
}

bool Game::changeState(GameState newState) {
    if (!m_stateMachine.transitionTo(newState)) {
        return false;
    }
    m_dispatcher->notify(&IGameObserver::onGameStateChanged, newState);
    return true;
}

// ---------------- Actualizare ----------------

void Game::update() {
    const double deltaSeconds = m_timeSource->getDeltaSeconds();
    if (!m_stateMachine.isPlaying() || deltaSeconds <= 0.0) {
        return;
    }

    updateClock(deltaSeconds);
    if (m_clock.isNightOver()) {
        winNight();
        return;
    }

    updatePower(deltaSeconds);
    updateAnimatronics(deltaSeconds);
}

void Game::updateClock(double deltaSeconds) {
    if (m_clock.advance(deltaSeconds)) {
        m_dispatcher->notify(&IGameObserver::onHourChanged, m_clock.getDisplayHour());
    }
}

void Game::updatePower(double deltaSeconds) {
    if (m_office.isPowerOut()) {
        return;
    }
    const int percentBefore = m_power.getPercent();
    m_power.drain(deltaSeconds, m_office.getActiveDeviceCount());
    if (m_power.getPercent() != percentBefore) {
        m_dispatcher->notify(&IGameObserver::onPowerChanged, m_power.getPercent());
    }
    if (m_power.isEmpty()) {
        triggerPowerOutage();
    }
}

void Game::updateAnimatronics(double deltaSeconds) {
    m_animatronics->update(deltaSeconds, makeSnapshot());
    if (m_animatronics->hasAttacked()) {
        loseNight(m_animatronics->getAttacker());
    }
}

void Game::triggerPowerOutage() {
    m_office.cutPower();
    m_animatronics->onPowerOutage();
    m_dispatcher->notify(&IGameObserver::onPowerOutage);
}

void Game::winNight() {
    m_unlockedNight = std::min(std::max(m_unlockedNight, m_currentNight + 1),
                               m_config.nightCount);
    m_dispatcher->notify(&IGameObserver::onNightWon, m_currentNight);
    changeState(GameState::NightWon);
}

void Game::loseNight(AnimatronicId attacker) {
    m_dispatcher->notify(&IGameObserver::onJumpscare, attacker);
    changeState(GameState::GameOver);
}

OfficeSnapshot Game::makeSnapshot() const {
    OfficeSnapshot snapshot;
    snapshot.leftDoorClosed = m_office.isDoorClosed(Side::Left);
    snapshot.rightDoorClosed = m_office.isDoorClosed(Side::Right);
    snapshot.monitorOpen = m_office.isMonitorOpen();
    snapshot.selectedCamera = m_office.getSelectedCamera();
    snapshot.powerOut = m_office.isPowerOut();
    snapshot.hoursPassed = m_clock.getHoursPassed();
    return snapshot;
}

// ---------------- Acțiunile jucătorului ----------------

void Game::toggleDoor(Side side) {
    if (m_stateMachine.isPlaying() && m_office.toggleDoor(side)) {
        m_dispatcher->notify(&IGameObserver::onDoorChanged, side, m_office.isDoorClosed(side));
    }
}

void Game::toggleLight(Side side) {
    if (m_stateMachine.isPlaying() && m_office.toggleLight(side)) {
        m_dispatcher->notify(&IGameObserver::onLightChanged, side, m_office.isLightOn(side));
    }
}

void Game::toggleMonitor() {
    if (m_stateMachine.isPlaying() && m_office.toggleMonitor()) {
        m_dispatcher->notify(&IGameObserver::onMonitorChanged, m_office.isMonitorOpen());
    }
}

void Game::selectCamera(CameraId camera) {
    if (m_stateMachine.isPlaying() && m_office.selectCamera(camera)) {
        m_dispatcher->notify(&IGameObserver::onCameraChanged, camera);
    }
}

// ---------------- Interogări ----------------

GameState Game::getState() const { return m_stateMachine.getState(); }
int Game::getNight() const { return m_currentNight; }
int Game::getHour() const { return m_clock.getDisplayHour(); }
int Game::getPowerPercent() const { return m_power.getPercent(); }
bool Game::isDoorClosed(Side side) const { return m_office.isDoorClosed(side); }
bool Game::isLightOn(Side side) const { return m_office.isLightOn(side); }
bool Game::isMonitorOpen() const { return m_office.isMonitorOpen(); }
CameraId Game::getSelectedCamera() const { return m_office.getSelectedCamera(); }

Room Game::getAnimatronicRoom(AnimatronicId animatronic) const {
    return m_animatronics->getRoom(animatronic);
}

} // namespace nightshift
