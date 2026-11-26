#pragma once

#include <memory>

#include "IGameObserver.h"


class IGameSubject
{
public:
    virtual ~IGameSubject() = default;

    virtual void addObserver(const std::shared_ptr<IGameObserver>& observer) = 0;
    virtual void removeObserver(const std::shared_ptr<IGameObserver>& observer) = 0;
};
