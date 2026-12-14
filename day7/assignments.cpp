
// Task 1. Create two threads. One prints numbers from 1 to 5 and another prints numbers from 6 to 10.

#include <iostream>
#include <thread>


void print1to5(){
    for(int i=1; i<=5; i++){
        std::cout << i << "\n";
    }
}

void print6to10(){
    for(int i=6; i<=10; i++){
        std::cout << i << "\n";
    }
}

int main1(){
    std::thread t1(print1to5);
    std::thread t2(print6to10);

    t1.join();
    t2.join();
    return 0;
}


//Task 2. Pass an integer by value to a thread and modify it. Check whether the original variable changes.


void updateInteger(int num){
    num = 234;
}

int main2(){
    int num = 23;
    std::thread t1(updateInteger, num);

    t1.join();
    std::cout << num << "\n";
    return 0;
}



//Task 3. Pass an integer by reference and increase its value by 100.

#include <functional>
void increaseBy100(int &num){
    num +=100;
}

int main3(){
    int num = 25;
    std::thread t1(increaseBy100, std::ref(num));

    t1.join();
    std::cout << num << "\n";

    return 0;
}


//Task 4. Create a vector containing 5 threads and make each print its thread ID.

#include <vector>

void print(){
    std::cout << std::this_thread::get_id() << "\n";
}

int main4() {
    std::vector<std::thread> threads;

    for(int i=0; i<=5; i++){
        threads.emplace_back(print);
    }

    for( auto& t : threads){
        t.join();
    }

    return 0;
}

//Task 5. Demonstrate the difference between join() and detach().

#include <chrono>
void joinFunc(){
    std::cout << "hello i am inside joinFunc 1 \n";

    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "hello i am inside joinFunc 2 \n";

}
int main5(){
    std::thread t1(joinFunc);

    std::cout<<" hi inside main before join \n";
    t1.join(); // it stops main function

    std::cout<<" hi inside main after join \n";
    return 0;
}

//detach

void detachFunc(){
    std::cout << "hello i am inside detachFunc 1 \n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "hello i am inside detachFunc 2 \n";
}
int main(){
    std::thread t1(detachFunc);

    std::cout<<" hi inside main before detach \n";
    t1.detach(); // it stops main function

    std::cout<<" hi inside main after detach \n";
    return 0;
}

