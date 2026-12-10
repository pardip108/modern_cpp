// Smart Pointers: shared_ptr, unique_ptr and weak_ptr.

//Model exclusive, shared and observing ownership; demonstrate destruction order and cycle breaking.


/*
Smart Pointers in Modern C++ (C++11)
Smart pointers are part of the Modern C++ memory management system.

They automatically manage dynamically allocated memory. We don't need to manually call delete in most cases.
*/

#include <iostream>
#include <memory>


// int* ptr = new int(10);

// std::cout << *ptr;

// delete ptr;  // Manually free memory


/*
Problem: If we forget delete, memory leaks can occur.

Smart pointers solve this problem using RAII (Resource Acquisition Is Initialization).

There are three important smart pointers:
1. unique_ptr
2. shared_ptr
3. weak_ptr
*/



int main1(){

    std::shared_ptr<int> ptr1 = std::make_shared<int>(13);
    std::cout<< *ptr1 <<"\n";

    return 0;
}


/*
1. unique_ptr
Exclusive ownership
- Only one smart pointer can own an object at a time.
- Cannot be copied.
- Can be moved using std::move.
- Automatically deletes the object when it goes out of scope.

Remember:

unique_ptr = One owner at a time.
*/


using namespace std;

int main2() {

    unique_ptr<int> ptr1 = make_unique<int>(100);

    cout << *ptr1 << endl;

    // Cannot copy unique_ptr
    // unique_ptr<int> ptr2 = ptr1; // Error

    // Ownership transfer
    unique_ptr<int> ptr2 = move(ptr1);

    cout << *ptr2 << endl;

    if (ptr1 == nullptr) {
        cout << "ptr1 has no ownership";
    }

    return 0;
}


/*

2. shared_ptr
Shared ownership
- Multiple smart pointers can own the same object.
- Maintains a reference count.
- When one pointer is destroyed, the reference count decreases.
- Object is deleted when the reference count becomes zero.
    Remember:

shared_ptr = Multiple owners, shared reference count.

*/

int main3() {

    shared_ptr<int> ptr1 = make_shared<int>(100);

    cout << "Count: " << ptr1.use_count() << endl;

    shared_ptr<int> ptr2 = ptr1;

    cout << "Count: " << ptr1.use_count() << endl;

    shared_ptr<int> ptr3 = ptr1;

    cout << "Count: " << ptr1.use_count() << endl;

    return 0;
}

/*
3. weak_ptr
Non-owning reference
- Does not own the object.
- Does not increase the reference count.
- Used with shared_ptr.
- Helps prevent circular references.
- Before accessing the object, use lock().
*/

int main4() {

    shared_ptr<int> ptr1 = make_shared<int>(100);

    weak_ptr<int> ptr2 = ptr1;

    std::cout << "Shared Count: "
         << ptr1.use_count() << endl;

    if (auto temp = ptr2.lock()) {  // can not do ,  ptr2-> something or, *ptr2 only using lock() get temporary shared object
        std::cout << "Value: " << *temp << endl;
    }



    return 0;
}

/*
4. Difference between all three
Feature	            unique_ptr	    shared_ptr	        weak_ptr
Ownership	        Exclusive	    Shared	            None
Copying	            No	            Yes	                Yes
Moving	            Yes	            Yes	                Yes
Reference count	    No	            Yes	                No ownership count
Automatic cleanup	Yes	            Yes	                No ownership
Main purpose	    Single owner	Multiple owners	    Observe object
*/

int main()
{
    char *x = nullptr;

    std::cout<<x <<endl;
}