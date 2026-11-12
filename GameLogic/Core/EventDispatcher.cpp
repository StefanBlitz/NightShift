#include "EventDispatcher.h"

#include <algorithm>

namespace nightshift {

void EventDispatcher::addObserver(std::shared_ptr<IGameObserver> observer) {
    if (!observer) {
        return;
    }
    const bool alreadyAdded =
        std::find(m_observers.begin(), m_observers.end(), observer) != m_observers.end();
    if (!alreadyAdded) {
        m_observers.push_back(std::move(observer));
    }
}

void EventDispatcher::removeObserver(const std::shared_ptr<IGameObserver>& observer) {
    m_observers.erase(std::remove(m_observers.begin(), m_observers.end(), observer),
                      m_observers.end());
}

std::size_t EventDispatcher::getObserverCount() const {
    return m_observers.size();
}

void EventDispatcher::notifyAnimatronicMoved(EAnimatronicType animatronic, ERoom from, ERoom to) {
    notify(&IGameObserver::onAnimatronicMoved, animatronic, from, to);
}

} // namespace nightshift
