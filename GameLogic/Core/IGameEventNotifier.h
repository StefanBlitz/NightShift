#pragma once

#include "../API/Enums.h"

namespace nightshift {

// Interfața internă prin care sistemul de animatronici (Vlad) anunță
// observatorii, fără să depindă de EventDispatcher. NU face parte din API.
class IGameEventNotifier {
public:
    virtual ~IGameEventNotifier() = default;

    virtual void notifyAnimatronicMoved(EAnimatronicType animatronic, ERoom from, ERoom to) = 0;
};

} // namespace nightshift
