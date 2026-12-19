#include "concurrency_demo.h"

#include <iostream>

int main()
{
    std::cout << "========================================\n";
    std::cout << "     MODERN C++ CONCURRENCY DEMO\n";
    std::cout << "========================================\n";

    runRaceConditionDemo();
    runMutexDemo();
    runLockGuardDemo();
    runUniqueLockDemo();
    runTimedMutexDemo();

    std::cout << "\nAll concurrency demonstrations completed.\n";
    return 0;
}
