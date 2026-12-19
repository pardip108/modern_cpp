#include "concurrency_demo.h"

#include <iostream>
#include <mutex>
#include <thread>

namespace {
int counterWithMutex = 0;
std::mutex counterMutex;

void incrementWithManualLock()
{
    for (int i = 0; i < 100000; ++i) {
        counterMutex.lock();
        ++counterWithMutex;
        counterMutex.unlock();
    }
}
}

void runMutexDemo()
{
    std::cout << "\n[2] std::mutex (MANUAL LOCK/UNLOCK)\n";
    counterWithMutex = 0;

    std::thread first(incrementWithManualLock);
    std::thread second(incrementWithManualLock);

    first.join();
    second.join();

    std::cout << "Final counter: " << counterWithMutex << " (expected 200000)\n";
    std::cout << "A mutex protects the critical section from concurrent access.\n";
}
