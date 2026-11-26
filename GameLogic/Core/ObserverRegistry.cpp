#include "../pch.h"
#include "ObserverRegistry.h"

#include <algorithm>

void ObserverRegistry::add(const std::shared_ptr<IGameObserver>& observer)
{
    if (observer && !contains(observer))
    {
        observers_.push_back(observer);
    }
}

void ObserverRegistry::remove(const std::shared_ptr<IGameObserver>& observer)
{
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [&observer](const std::weak_ptr<IGameObserver>& registered) { return registered.lock() == observer; }),
        observers_.end());
}

bool ObserverRegistry::contains(const std::shared_ptr<IGameObserver>& observer) const
{
    return std::any_of(observers_.begin(), observers_.end(),
        [&observer](const std::weak_ptr<IGameObserver>& registered) { return registered.lock() == observer; });
}

void ObserverRegistry::removeExpired()
{
    remove(nullptr);
}
