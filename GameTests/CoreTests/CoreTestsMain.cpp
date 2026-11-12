#include <gmock/gmock.h>

// Punctul de intrare pentru teste (vcpkg nu leagă automat gtest_main/gmock_main).
// TEMPORAR: dacă Clinci adaugă un main propriu în GameTests, acest fișier se șterge.
int main(int argc, char** argv) {
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
