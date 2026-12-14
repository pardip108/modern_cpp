
/*

Concurrency in Modern C++ - Part 1: Understanding thread, process, CPU core and related concurrency terminology;
 creating std::thread instances; passing parameters by value and reference;
 \ creating a container of std::thread instances; join versus detach.

*/


/*
This is an important topic for your KPIT C++ training because concurrency is widely used in performance-critical applications, automotive software, servers, and real-time systems.
before it understand these terms

1.1 Program vs Process vs Thread
Term	            Meaning	                                        Example
Program	            A set of instructions stored in a file	        Chrome executable
Process	            A running instance of a program	Running         Chrome
Thread	            A unit of execution inside a process	        Chrome handling a task
CPU Core	        Hardware unit that executes instructions	    Intel i5 has multiple cores

Simple example:

Imagine you open Chrome.
- Program: Chrome installed on your computer.
- Process: Chrome is running.
- Threads: One thread handles UI, another handles networking, another handles other tasks.
- CPU Core: The processor executes these threads.



1.2 What is concurrency?
Concurrency means multiple tasks make progress during overlapping periods of time.

Example:

Without concurrency:
1. Download a file.
2. Read a file.
3. Process the file.
One task completes before the next begins.

With concurrency:
- Thread 1 downloads a file.
- Thread 2 reads another file.
- Thread 3 processes available data.

Important terminology:
Concept	Explanation
Concurrency	Multiple tasks make progress over overlapping periods
Parallelism	Multiple tasks execute simultaneously
Multithreading	Using multiple threads in a process
Multitasking	OS manages multiple tasks
Synchronization	Coordinating access to shared resources

Remember: Concurrency doesn't always mean parallel execution. Parallelism requires actual simultaneous execution.

diff b/w parallelism and concurrency,
imp- concurrency work in both, in single core and multiple core, for parallelism , it use multiple core for multiple task 
     concurrency means, using context switching it execute diff-diff job, but in parallelism generally do one task in multiple cores, means it divide one task and give to processor
     for more search in google

*/


/*
2. Creating std::thread instances
In Modern C++, we use the <thread> header to create threads.
*/

//without thread

#include <iostream>

void task1() {
    std::cout << "Task 1 running\n";
}

void task2() {
    std::cout << "Task 2 running\n";
}

int main1() {
    task1();
    task2();

    return 0;
}
//Here, task1 finishes before task2 starts.

#include <thread>
//using moder cpp
int main2() {

    std::thread t1(task1);
    std::thread t2(task2);

    t1.join();
    t2.join();

    return 0;
}
//ask to google how it is working behind the scene step by step. flow of execution
// when i do std::thread t1(task1) // here task1 start executing , here it means calling a func, 
// t1.join() is only mean, ki main function will stop here untill t1 thread is not finish, if it aready finish then at that time it sits in idle means stop and sit idle
// if t2 finish early it also sit idle, then after this means if t1.join() still work then main will sit idle and as t1 finish, it will stop then awake main, and then 
//after the t1.join() t1 will clear , and then main go to next line, fi t2. finish , then after t2.join() t2 will be clear and finally main will be clear from memory


//passing parameter
void printNumber(int num) {
    num = num + 10;
    std::cout << "Thread value: " << num << '\n';
}

int main3() {

    int number = 20;

    std::thread t1(printNumber, number);

    t1.join();

    std::cout << "Main value: " << number << '\n';

    return 0;
}

/*
3.2 Passing parameters by reference
Sometimes we want the thread to modify the original variable.

For this, we use std::ref().
#include <iostream>
#include <thread>
#include <functional>

void updateNumber(int& num) {
    num = num + 10;
}

int main() {

    int number = 20;

    std::thread t1(updateNumber, std::ref(number));  //reference wrapper

    t1.join();

    std::cout << "Main value: " << number << '\n';

    return 0;
}

Why use std::ref()?

Normally, std::thread stores copies of its arguments.

std::ref() tells it to pass a reference instead.
*/







/*

How emplace_back vs. push_back Differ Here


Feature	                        threads.emplace_back(printTask, i)	                    threads.push_back(...)
Syntax	                        Pass the thread's arguments directly.	                Must explicitly create a std::thread object first.
What Happens in Memory	        Constructs the std::thread in-place directly inside the vector's memory buffer.	Creates a temporary std::thread object, moves it into the vector, then destroys the empty temporary.
Valid Code	                    threads.emplace_back(printTask, i);	                    threads.push_back(std::thread(printTask, i));



Why std::thread Must Be Moved (Not Copied)

A std::thread represents a unique OS thread—it cannot be copied (its copy constructor is deleted)., LEARN ABOUT IT MORE FROM GOOGLE
*/


/*
4. Creating a container of std::thread instances
Sometimes we need to create multiple threads dynamically.

For example, suppose we want to execute the same task using five different threads.

We can use std::vector<std::thread>.

*/

#include<vector>
void printTask(int id) {
    std::cout << "Thread " << id << " is running\n";
}

int main4() {

    std::vector<std::thread> threads;

    for (int i = 1; i <= 5; i++) {
        threads.emplace_back(printTask, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    return 0;
}

/*
Why use emplace_back() instead of push_back()?
- push_back() inserts an existing object.
- emplace_back() constructs an object directly inside the container.
*/


//5. Join vs Detach
//join

void downloadFile() {
    std::cout << "Downloading file...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Download completed!\n";
}

int main5() {

    std::thread t1(downloadFile);

    t1.join();

    std::cout << "Main function completed\n";

    return 0;
}

/*Downloading file...
Download completed!
Main function completed*/


/*
5.2 detach()
detach() separates the thread from its std::thread object.
*/


#include <chrono>

void backgroundTask() {
    std::cout << "Background task started\n";

    std::this_thread::sleep_for(std::chrono::seconds(2));

    std::cout << "Background task completed\n";
}

int main5() {

    std::thread t1(backgroundTask);

    t1.detach();

    std::cout << "Main function completed\n";

    return 0;
}

/*Background task started
Main function completed*/

//The program may terminate before the background task finishes.

/*
Q. What happens if we destroy a std::thread object without calling join() or detach()?

Answer:

If the thread is still joinable, its destructor calls std::terminate(), which terminates the program.


*/



/*

6. Important Modern C++ thread functions
Function	        Purpose
std::thread	        Creates a new thread
join()	            Waits for thread completion
detach()	        Separates thread execution
joinable()	        Checks whether thread is joinable
get_id()	        Returns thread ID
hardware_concurrency()	Gives an estimate of available hardware threads
sleep_for()	        Suspends current thread for a duration

*/



int main6() {

    std::cout << "Thread ID: "
              << std::this_thread::get_id() << '\n';

    std::cout << "Hardware threads: "
              << std::thread::hardware_concurrency() << '\n';

    return 0;
}


//g++ -std=c++17 main.cpp -o main -pthread
//./main

//-pthread enables the appropriate threading support during compilation and linking.


// very very important

/*

1. std::thread Member Functions

These are called directly on a std::thread object (like t1.join()):

Function	                Return Type	                What It Does
join()	                    void	Blocks the calling thread until t1 finishes its execution.
detach()	                void	Separates the thread from the std::thread object so it runs independently in the background.
joinable()	                bool	Returns true if the object represents an active thread that hasn't been joined or detached yet; otherwise false.
get_id()	                std::thread::id	Returns a unique identifier for the thread (or a default-constructed empty ID if not joinable).
swap(other)	                void	Exchanges the underlying thread handles of two std::thread objects (t1.swap(t2)).
native_handle()	            native_handle_type	Returns the underlying OS-specific handle (e.g., pthread_t on Linux, HANDLE on Windows) for low-level OS APIs.


2. Static Member Function

Called on the class itself (std::thread::hardware_concurrency()), not on an object:
• hardware_concurrency() (unsigned int): Returns the number of concurrent threads supported by the hardware (typically the number of logical CPU cores). Returns 0 if the system cannot detect it.

3. std::this_thread Helper Functions

The <thread> header also provides the std::this_thread namespace with 4 functions that control whichever thread is currently executing that line of code:
• std::this_thread::get_id(): Returns the ID of the current running thread.
• std::this_thread::sleep_for(duration): Pauses the current thread for a relative time (e.g., std::chrono::seconds(2) or std::chrono::milliseconds(500)).
• std::this_thread::sleep_until(time_point): Pauses the current thread until a specific clock time is reached.
• std::this_thread::yield(): Hints to the OS scheduler to pause the current thread briefly and let other waiting threads run.

*/

//know one point, these are (this_thread ) ar not a part of thread class but are part of thread header file okay, 
//also know about chrono time