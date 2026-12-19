#include "concurrency_demo.h"

#include <iostream>
#include <thread>

namespace {
int sharedCounter = 0;

void incrementWithoutLock()
{
    for (int i = 0; i < 100000; ++i) {
        // Intentionally unsynchronised: this creates a data race.
        ++sharedCounter;
    }
}
}

void runRaceConditionDemo()
{
    std::cout << "\n[1] RACE CONDITION (UNSAFE EXAMPLE)\n";
    sharedCounter = 0;

    std::thread first(incrementWithoutLock);
    std::thread second(incrementWithoutLock);

    first.join();
    second.join();

    std::cout << "Expected count: 200000\n";
    std::cout << "Observed count: " << sharedCounter << "\n";
    std::cout << "Note: this program has a C++ data race; the result is not reliable.\n";
}
