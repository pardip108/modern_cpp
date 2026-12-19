/*
Concurrency in Modern C++ - Part 2: 
Race conditions and thread synchronisation using std::mutex,
 std::lock_guard, std::unique_lock and std::timed_mutex.
*/

/*
1. What is a Race Condition?
A race condition happens when multiple threads access the same shared data
 concurrently, and at least one thread modifies it, without proper synchronisation.
*/

/*
For example, suppose two threads increment the same counter 100,000 times.
Expected result
200,000
Thread 1: 100,000 increments + Thread 2: 100,000 increments

Without synchronisation
Race condition
The actual result may be less than 200,000 because some updates can be lost.
*/


#include <iostream>
#include <thread>

int counter = 0;

void increment() {
    for (int i = 0; i < 100000; i++) {
        counter++;
    }
}

int main1() {
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    std::cout << "Counter: " << counter << std::endl;

    return 0;
}


/*
2. std::mutex
mutex stands for Mutual Exclusion.

A mutex allows only one thread at a time to enter a protected section of code.

Think of it like a bathroom with one key:
- Person 1 takes the key and enters.
- Person 2 waits until the key becomes available.
- Person 1 leaves and releases the key.
- Person 2 can now enter.*/

//race condition solve



#include <mutex>

int counter = 0;

std::mutex mtx;

void increment() {
    for (int i = 0; i < 100000; i++) {

        mtx.lock();

        counter++;

        mtx.unlock();
    }
}

int main2() {

    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    std::cout << "Counter: " << counter << std::endl;

    return 0;
}


/*Important functions
Function	Meaning
mtx.lock()	Acquires the mutex. Waits if unavailable. return nothing
mtx.unlock()	Releases the mutex. return nothing
mtx.try_lock()	Tries to acquire without waiting - return true if it can lock, othere wise return false */


/*
Problem with manual lock/unlock:

What if an exception occurs after lock() but before unlock()?

The mutex may remain locked, causing other threads to wait forever.

This problem is called a deadlock-like waiting situation, and it can be avoided using RAII wrappers.
*/

/*3. std::lock_guard
std::lock_guard automatically locks and unlocks a mutex.

It follows the RAII (Resource Acquisition Is Initialization) principle.
- When the object is created, the mutex gets locked.
- When the object goes out of scope, the mutex gets unlocked automatically.*/




int counter = 0;

std::mutex mtx;

void increment() {

    for (int i = 0; i < 100000; i++) {

        std::lock_guard<std::mutex> lock(mtx);

        counter++;

    }
}

int main3() {

    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    std::cout << "Counter: " << counter << std::endl;

    return 0;
}

/*
4. std::unique_lock
std::unique_lock is more flexible than std::lock_guard.

It provides:
- Manual locking and unlocking.
- Deferred locking. // don't lock yet, but create the lock only not apply lock
- Try locking.
- Moving ownership of a lock.
- Compatibility with condition variables.
*/


void increment() {

    for (int i = 0; i < 5; i++) {

        std::unique_lock<std::mutex> lock(mtx);

        counter++;

        std::cout << "Counter: " << counter << std::endl;

        lock.unlock();

        // Other operations can happen here
    }
}

int main4() {

    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    return 0;
}


/*
Here, we explicitly unlock the mutex before the unique_lock object goes out of scope.
Deferred locking
Sometimes, we want to create a lock object without locking the mutex immediately.

We can use std::defer_lock.
*/



int main6() {

    std::mutex mtx;

    std::unique_lock<std::mutex> lock(
        mtx, std::defer_lock
    );  //lock created but not acquired this means, if there is lock already in mtx no problem becuase we are not using this lock for performing something just created okay

    std::cout << "Lock created but not acquired\n";

    lock.lock(); //here are are locking if someone has taken mtx then it wait here

    std::cout << "Mutex acquired\n";

    lock.unlock();

    std::cout << "Mutex released\n";

    return 0;
}


/*Other useful options:
Option	                            Meaning
std::defer_lock	                    Create lock without acquiring mutex.
std::try_to_lock	                Try to acquire immediately without waiting.
std::adopt_lock                     Take ownership of a mutex already locked by the current thread.*/


/*5. std::timed_mutex
A std::timed_mutex is similar to a normal mutex, but it allows a thread to wait for a limited amount of time to acquire a lock.

It provides:
- try_lock()
- try_lock_for()
- try_lock_until()*/

/*

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

std::timed_mutex mtx;

void task(int id) {

    if (mtx.try_lock_for(
        std::chrono::seconds(2))) {

        std::cout << "Thread " << id
                  << " acquired lock\n";

        std::this_thread::sleep_for(
            std::chrono::seconds(3));

        mtx.unlock();

        std::cout << "Thread " << id
                  << " released lock\n";

    } else {

        std::cout << "Thread " << id
                  << " could not acquire lock\n";
    }
}

int main() {

    std::thread t1(task, 1);
    std::thread t2(task, 2);

    t1.join();
    t2.join();

    return 0;
}

Thread 1 acquired lock
Thread 2 could not acquire lock
Thread 1 released lock




6. Difference between all four
Feature	                    mutex   lock_guard    unique_lock	timed_mutex
Locks mutex	                Yes	Yes	Yes	Yes
Automatic unlock	        No	Yes	Yes	No, unless wrapped
Manual unlock	            Yes	No	Yes	Yes
Deferred locking	        No	No	Yes	Through unique_lock
Timed waiting	            No	No	No	Yes
Main purpose	            Basic locking	Simple safe locking	Flexible locking	Time-limited locking

*/


/*
7. What is a Critical Section?
A critical section is the part of a program where shared resources are accessed or modified.

Only one thread can execute this protected section using the same mutex at a time.

Important: Every thread accessing the shared resource must follow the same synchronisation mechanism. Locking only one thread's code is not enough.
*/


#include <iostream>
#include <thread>
#include <mutex>

class BankAccount {

private:
    int balance;
    std::mutex mtx;

public:

    BankAccount(int amount) : balance(amount) {}

    void withdraw(int amount) {

        std::lock_guard<std::mutex> lock(mtx);

        if (balance >= amount) {

            balance -= amount;

            std::cout << "Withdrawn: "
                      << amount << std::endl;

        } else {

            std::cout << "Insufficient balance\n";
        }
    }

    void showBalance() {

        std::lock_guard<std::mutex> lock(mtx);

        std::cout << "Balance: "
                  << balance << std::endl;
    }
};

int main() {

    BankAccount account(1000);

    std::thread t1(
        &BankAccount::withdraw, &account, 700
    );

    std::thread t2(
        &BankAccount::withdraw, &account, 700
    );

    t1.join();
    t2.join();

    account.showBalance();

    return 0;
}


/*Q1. What is a race condition?

A race condition occurs when multiple threads access shared data concurrently and the result depends on their execution timing, without proper synchronisation.

Q2. What is the difference between mutex and lock_guard?

A mutex is the actual locking mechanism. A lock_guard is an RAII wrapper that automatically locks and unlocks the mutex.

Q3. What is the difference between lock_guard and unique_lock?

lock_guard is simple and cannot manually unlock or relock. unique_lock provides additional flexibility, such as deferred locking and manual unlocking.

Q4. What is timed_mutex?

It is a mutex that supports time-limited locking operations, such as try_lock_for().

Q5. What is deadlock?

Deadlock occurs when two or more threads wait indefinitely for resources held by one another.

Q6. What is RAII?

RAII means Resource Acquisition Is Initialization. Resources are acquired during object construction and released automatically during object destruction.*/

// 10. Compilation and Execution
// Save your program as main.cpp.

// Compile using GCC:

//g++ -std=c++11 -pthread main.cpp -o main