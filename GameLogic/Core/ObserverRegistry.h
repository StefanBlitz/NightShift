#pragma once

#include <memory>
#include <vector>

#include "../API/IGameObserver.h"

class ObserverRegistry
{
public:
    void add(const std::shared_ptr<IGameObserver>& observer);
    void remove(const std::shared_ptr<IGameObserver>& observer);

    template <typename... EventParameters, typename... EventArguments>
    void notify(void (IGameObserver::*event)(EventParameters...), const EventArguments&... arguments)
    {
        removeExpired();

        const std::vector<std::weak_ptr<IGameObserver>> observersAtStart = observers_;
        for (const std::weak_ptr<IGameObserver>& weakObserver : observersAtStart)
        {
            const std::shared_ptr<IGameObserver> observer = weakObserver.lock();
            if (observer && contains(observer))
            {
                (observer.get()->*event)(arguments...);
            }
        }
    }

private:
    bool contains(const std::shared_ptr<IGameObserver>& observer) const;
    void removeExpired();

    std::vector<std::weak_ptr<IGameObserver>> observers_;
};
