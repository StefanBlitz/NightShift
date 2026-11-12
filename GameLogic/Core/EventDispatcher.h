#pragma once

#include <memory>
#include <vector>

#include "../API/IGameObserver.h"
#include "IGameEventNotifier.h"

namespace nightshift {

// Subiectul din pattern-ul Observer.
// Ține lista de observatori și le trimite evenimentele.
// notify() e scris o singură dată și merge pentru orice metodă din IGameObserver:
//     dispatcher.notify(&IGameObserver::onDoorChanged, EOfficeSide::Left, true);
// Implementează și IGameEventNotifier, ca animatronicii să poată anunța mutările.
class EventDispatcher : public IGameEventNotifier {
public:
    void addObserver(std::shared_ptr<IGameObserver> observer);
    void removeObserver(const std::shared_ptr<IGameObserver>& observer);
    std::size_t getObserverCount() const;

    void notifyAnimatronicMoved(EAnimatronicType animatronic, ERoom from, ERoom to) override;

    template <typename Method, typename... Args>
    void notify(Method method, const Args&... args) const {
        // Copie a listei: un observator se poate scoate singur în timpul notificării.
        const auto observers = m_observers;
        for (const auto& observer : observers) {
            ((*observer).*method)(args...);
        }
    }

private:
    std::vector<std::shared_ptr<IGameObserver>> m_observers;
};

} // namespace nightshift
