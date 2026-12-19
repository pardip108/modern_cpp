#include "concurrency_demo.h"

#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

namespace {
std::timed_mutex timedMutex;

void holdTimedMutex()
{
    std::unique_lock<std::timed_mutex> lock(timedMutex);
    std::cout << "Thread 1 acquired the timed mutex and will hold it for 2 seconds.\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Thread 1 is releasing the timed mutex.\n";
}

void tryTimedMutex()
{
    std::cout << "Thread 2 will wait for at most 500 milliseconds.\n";

    if (timedMutex.try_lock_for(std::chrono::milliseconds(500))) {
        std::cout << "Thread 2 acquired the timed mutex.\n";
        timedMutex.unlock();
    } else {
        std::cout << "Thread 2 timed out: mutex was not available.\n";
    }
}
}

void runTimedMutexDemo()
{
    std::cout << "\n[5] std::timed_mutex (TIME-LIMITED LOCKING)\n";

    std::thread first(holdTimedMutex);
    // Give thread 1 time to acquire the mutex before thread 2 tries.
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::thread second(tryTimedMutex);

    first.join();
    second.join();
}
