#pragma once

namespace nightshift {

// Sursa de timp primită din exterior.
// Interfața grafică o implementează cu un ceas real (de ex. sf::Clock),
// testele cu un mock care întoarce valori fixe.
class ITimeSource {
public:
    virtual ~ITimeSource() = default;

    // Secundele trecute de la apelul anterior.
    virtual double getDeltaSeconds() = 0;
};

} // namespace nightshift
