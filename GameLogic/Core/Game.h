#pragma once

#include <memory>
#include <optional>

#include "../API/IGame.h"
#include "GameStateMachine.h"
#include "IAnimatronicMoveListener.h"
#include "IAnimatronicSystem.h"
#include "NightClock.h"
#include "ObserverRegistry.h"
#include "Office.h"
#include "PowerSupply.h"

class Game final : public IGame, private IAnimatronicMoveListener
{
public:
    explicit Game(std::unique_ptr<IAnimatronicSystem> animatronics);
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void addObserver(const std::shared_ptr<IGameObserver>& observer) override;
    void removeObserver(const std::shared_ptr<IGameObserver>& observer) override;

    void startNewGame() override;
    void continueGame() override;
    void pause() override;
    void resume() override;
    void returnToMenu() override;

    void update(double deltaSeconds) override;

    void toggleDoor(ESide side) override;
    void toggleLight(ESide side) override;
    void toggleMonitor() override;
    void selectCamera(ECamera camera) override;

    EGameState getState() const override;
    bool canContinue() const override;
    int getNight() const override;
    int getHour() const override;
    int getPowerPercent() const override;
    bool isPowerOut() const override;

    EDoorState getDoorState(ESide side) const override;
    ELightState getLightState(ESide side) const override;
    EMonitorState getMonitorState() const override;
    ECamera getSelectedCamera() const override;

    std::vector<EAnimatronicType> getAnimatronicsOnCamera(ECamera camera) const override;
    std::vector<EAnimatronicType> getAnimatronicsSeenAtDoor(ESide side) const override;

private:
    void onAnimatronicMoved(EAnimatronicType type, ERoom from, ERoom to) override;

    bool isPlaying() const;
    bool canStartNight() const;
    void startNight(int night);
    void resetNight();
    void advance(double stepSeconds);
    void advancePower(double stepSeconds);
    void advanceClock(double stepSeconds);
    void advanceAnimatronics(double stepSeconds);
    void winNight();
    void changeState(EGameState nextState);
    OfficeSnapshot takeOfficeSnapshot() const;

    ObserverRegistry observers_;
    PowerSupply powerSupply_;
    Office office_;
    NightClock clock_;
    GameStateMachine stateMachine_;
    std::unique_ptr<IAnimatronicSystem> animatronics_;
    int night_ = 1;
    std::optional<int> nightToContinue_;
};
