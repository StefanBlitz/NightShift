#pragma once

namespace nightshift {

// Generatorul aleator primit din exterior (folosit de animatronici).
// În teste se înlocuiește cu un mock, ca rezultatul să fie previzibil.
class IRandomSource {
public:
    virtual ~IRandomSource() = default;

    // Număr întreg în intervalul [minInclusive, maxInclusive].
    virtual int nextInt(int minInclusive, int maxInclusive) = 0;
};

} // namespace nightshift
