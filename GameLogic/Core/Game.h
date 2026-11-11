#pragma once

#include <memory>

#include "../API/IGame.h"
#include "../API/ITimeSource.h"
#include "EventDispatcher.h"
#include "GameConfig.h"
#include "GameStateMachine.h"
#include "IAnimatronicSystem.h"
#include "NightClock.h"
#include "Office.h"
#include "PowerSystem.h"

namespace nightshift {

// Implementarea concretă a jocului. Ascunsă: exteriorul vede doar IGame.
// Leagă între ele ceasul, energia, biroul, stările și animatronicii,
// și anunță observatorii prin EventDispatcher.
class Game : public IGame {
public:
    Game(const GameConfig& config,
         std::shared_ptr<ITimeSource> timeSource,
         std::shared_ptr<EventDispatcher> dispatcher,
         std::unique_ptr<IAnimatronicSystem> animatronics);

    void addObserver(std::shared_ptr<IGameObserver> observer) override;
    void removeObserver(const std::shared_ptr<IGameObserver>& observer) override;

    void startNewNight() override;
    void continueNight() override;
    void pause() override;
    void resume() override;
    void returnToMenu() override;
    void update() override;

    void toggleDoor(Side side) override;
    void toggleLight(Side side) override;
    void toggleMonitor() override;
    void selectCamera(CameraId camera) override;

    GameState getState() const override;
    int getNight() const override;
    int getHour() const override;
    int getPowerPercent() const override;
    bool isDoorClosed(Side side) const override;
    bool isLightOn(Side side) const override;
    bool isMonitorOpen() const override;
    CameraId getSelectedCamera() const override;
    Room getAnimatronicRoom(AnimatronicId animatronic) const override;

private:
    void startNight(int night);
    bool changeState(GameState newState);
    void updateClock(double deltaSeconds);
    void updatePower(double deltaSeconds);
    void updateAnimatronics(double deltaSeconds);
    void triggerPowerOutage();
    void winNight();
    void loseNight(AnimatronicId attacker);
    OfficeSnapshot makeSnapshot() const;

    GameConfig m_config;
    std::shared_ptr<ITimeSource> m_timeSource;
    std::shared_ptr<EventDispatcher> m_dispatcher;
    std::unique_ptr<IAnimatronicSystem> m_animatronics;

    GameStateMachine m_stateMachine;
    NightClock m_clock;
    PowerSystem m_power;
    Office m_office;

    int m_currentNight = 1;
    int m_unlockedNight = 1;
};

} // namespace nightshift
