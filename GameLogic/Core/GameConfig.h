#pragma once

// Toate valorile numerice ale jocului, într-un singur loc.
// Se folosesc atât în Core (Stefania), cât și în Animatronics (Vlad).

namespace nightshift {

struct GameConfig {
    // --- Nopți ---
    int nightCount = 5;

    // --- Ceas ---
    double secondsPerHour = 90.0;  // cât durează o oră din joc, în secunde reale
    int hoursPerNight = 6;         // de la 12 AM la 6 AM

    // --- Energie (procente) ---
    double startPower = 100.0;
    double baseDrainPerSecond = 0.10;    // consumul care există mereu
    double deviceDrainPerSecond = 0.10;  // în plus, pentru fiecare dispozitiv pornit

    // --- Animatronici (folosite de Vlad) ---
    double moveIntervalSeconds = 5.0;        // la cât timp „dă cu zarul” fiecare
    double doorAttackDelaySeconds = 3.0;     // cât stă la ușă înainte să atace
    double outageAttackMinSeconds = 5.0;     // atacul final după pana de curent
    double outageAttackMaxSeconds = 20.0;
    int maxAggression = 20;                  // zarul se dă între 1 și maxAggression
};

} // namespace nightshift
