#include "concurrency_demo.h"

#include <iostream>
#include <mutex>
#include <thread>

namespace {
int sharedValue = 0;
std::mutex uniqueLockMutex;

void updateWithUniqueLock(int amount)
{
    // defer_lock constructs the lock object without locking the mutex.
    std::unique_lock<std::mutex> lock(uniqueLockMutex, std::defer_lock);

    lock.lock();
    sharedValue += amount;
    std::cout << "Deferred lock acquired; shared value is now "
              << sharedValue << ".\n";

    lock.unlock();
    std::cout << "Thread explicitly unlocked the mutex.\n";
}
}

void runUniqueLockDemo()
{
    std::cout << "\n[4] std::unique_lock (DEFERRED + MANUAL UNLOCK)\n";
    sharedValue = 0;

    std::thread first(updateWithUniqueLock, 10);
    std::thread second(updateWithUniqueLock, 20);

    first.join();
    second.join();

    std::cout << "Final shared value: " << sharedValue << " (expected 30)\n";
}
