#include "concurrency_demo.h"

#include <iostream>
#include <mutex>
#include <thread>

namespace {
int counterWithLockGuard = 0;
std::mutex lockGuardMutex;

void incrementWithLockGuard()
{
    for (int i = 0; i < 100000; ++i) {
        std::lock_guard<std::mutex> lock(lockGuardMutex);
        ++counterWithLockGuard;
        // The mutex is automatically unlocked when lock leaves scope.
    }
}
}

void runLockGuardDemo()
{
    std::cout << "\n[3] std::lock_guard (AUTOMATIC LOCKING)\n";
    counterWithLockGuard = 0;

    std::thread first(incrementWithLockGuard);
    std::thread second(incrementWithLockGuard);

    first.join();
    second.join();

    std::cout << "Final counter: " << counterWithLockGuard << " (expected 200000)\n";
    std::cout << "RAII ensures the mutex is released when the guard leaves scope.\n";
}
