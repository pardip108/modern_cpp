/*
Modern C++ Essentials - Part 2: lvalue and rvalue concepts;
 call by value; call by reference using lvalue and rvalue reference semantics; 
 call by pointers. Create sample programs to demonstrate the difference.


 Study of STL Containers: std::array, std::vector and std::list.
*/

/*
Lvalue
An lvalue is an expression that refers to an object which has an identifiable memory location.*/

// int a = 23;   a = 20;   a is an lvalue

// - a is an lvalue.
// - It has a memory location.
// - We can access and modify it.




/*
Rvalue
An rvalue is generally a temporary value that does not represent a persistent, identifiable object through the expression.*/

/*
int a = 10;

int b = a + 5;

Here:
- a is an lvalue.
- a + 5 is an rvalue.
- 10 and 5 are literal values (integer literals are prvalues).
*/


/*
Expression	    Type
x	            Lvalue
10	            Rvalue
x + y	        Rvalue
++x	            Lvalue
x++	            Rvalue
std::move(x)    Xvalue (a type of rvalue)
"""Hello"""	    Lvalue (array expression)

*/

#include <iostream>
#include <utility> // std::move ke liye

int main2() {
    int a = 100;
    // int&& b = a;            // ❌ Compiler Error: cannot bind rvalue reference to lvalue
    int&& b = std::move(a);    // ✅ Valid! Ab 'b' aur 'a' dono ek hi memory ko point kar rahe hain

    b = 200; // 'b' ko badalne par asli 'a' bhi badal jayega!

    std::cout << "a = " << a << "\n"; // Output: 200 (Bilkul accessible hai!)
    std::cout << "b = " << b << "\n"; // Output: 200
    return 0;
}


/*
2. Call by Value
In call by value, a copy of the original variable is passed to the function.

Any changes made inside the function do not affect the original variable.
*/

/*
3. Call by Reference (Lvalue Reference)
In call by reference, we pass a reference to the original variable instead of creating a separate copy.

Changes made inside the function directly affect the original variable.

*/


/*
4. Call by Rvalue Reference
This is an important Modern C++ concept.

An rvalue reference is declared using &&.

It allows a function to accept temporary values and rvalues.
*/

void display(int&& x) {
    std::cout << "Received rvalue: " << x << std::endl;

    x = 200;

    std::cout << "Modified value: " << x << std::endl;
}

int main3() {

    display(100);

    return 0;
}



/*
5. Call by Pointer
In call by pointer, we pass the memory address of a variable to a function.

We use:
- & to get the address of a variable.
- * to declare a pointer and access the value at its address.

*/

void changeValue(int* x) {
    *x = 100;

    std::cout << "Inside function: " << *x << std::endl;
}

int main4() {
    int a = 10;

    std::cout << "Before function: " << a << std::endl;

    changeValue(&a);

    std::cout << "After function: " << a << std::endl;

    return 0;
}


/*
Feature	            Parameter	    Original modified?
Call by Value	    int x	        No
Lvalue Reference	int& x	        Yes
Rvalue Reference	int&& x	        Through accepted rvalue object
Pointer	            int* x	        Yes, if valid pointer
Const Reference	    const int& x	No

*/



// Call by value
void byValue(int x) {
    x = 100;
}

// Call by lvalue reference
void byLvalueReference(int& x) {
    x = 200;
}

// Call by rvalue reference
void byRvalueReference(int&& x) {
    x = 300;
}

// Call by pointer
void byPointer(int* x) {
    if (x != nullptr) {
        *x = 400;
    }
}

int main5() {
    int a = 10;

    byValue(a);
    std:: cout << "After value: " << a << std::endl;

    byLvalueReference(a);
    std::cout << "After lvalue reference: " << a << std::endl;

    byRvalueReference(50);
    std::cout << "After rvalue reference: " << a << std::endl;

    byPointer(&a);
    std::cout << "After pointer: " << a << std::endl;

    return 0;
}


/*1. What is STL?
STL stands for Standard Template Library.

It provides ready-made components in C++*/


/*
std::array is a container that stores a fixed number of elements.

It is introduced in C++11.
Important characteristics
- Fixed size.
- Stores elements in contiguous memory.
- Provides fast random access.
- Size cannot be increased or decreased after creation.
- Supports iterators.
*/

//syntax
//std::array<int, 5> numbers = {10, 20, 30, 40, 50};

//acess   numbers[index], numbers.at(idx);
//modify  numbers[2] = 34;
//size  numbers.size();

//travers   normal for loop   or for(auto number : numbers)

/*
Important functions of std::array
Function	Purpose
size()	    Returns number of elements
at(i)	    Accesses element with bounds checking
front()	    Returns first element
back()	    Returns last element
fill(value)	Fills all elements with a value
begin()	    Iterator to first element
end()	    Iterator past the last element
data()	    Returns pointer to underlying array

*/

//std::vector
//It is a dynamic array that can automatically grow or shrink as elements are inserted or removed.

/*
Important           functions of std::vector
Function	        Purpose
push_back()	        Adds element at end
pop_back()	        Removes last element
insert()	        Inserts at a position
erase()	            Removes element(s)
size()	            Number of elements
capacity()	        Allocated element capacity
resize()	        Changes number of elements
reserve()	        Requests capacity in advance
clear()	            Removes all elements
empty()	            Checks whether vector is empty
at()	            Access with bounds checking
*/



/*
4. std::list
Doubly linked list
std::list is a doubly linked list container.
*/

//std::list<int> numbers = {10, 20, 30};




#include <list>
#include <vector>
#include <array>


int main8() {

    std::list<int> numbers = {10, 20, 30};

    // Insert at beginning
    numbers.push_front(5);

    // Insert at end
    numbers.push_back(40);

    // Display list
    std::cout << "Initial list: ";

    for (int num : numbers) {
        std::cout << num << " ";
    }

    // Remove first element
    numbers.pop_front();

    // Remove last element
    numbers.pop_back();

    // Insert using iterator
    auto it = numbers.begin();
    ++it;

    numbers.insert(it, 15);

    std::cout << "\nAfter operations: ";

    for (int num : numbers) {
        std::cout << num << " ";
    }

    // Remove a specific value
    numbers.remove(20);

    std::cout << "\nAfter removing 20: ";

    for (int num : numbers) {
        std::cout << num << " ";
    }

    std::cout << "\nSize: " << numbers.size() << std::endl;

    return 0;
}


/*
Important functions of std::list
Function	Purpose
push_back()	Adds at end
push_front()	Adds at beginning
pop_back()	Removes last element
pop_front()	Removes first element
insert()	Inserts before an iterator
erase()	Removes element at iterator
remove()	Removes elements equal to a value
sort()	Sorts the list
reverse()	Reverses the list
unique()	Removes consecutive duplicate values
merge()	Merges sorted lists
splice()	Transfers elements between lists
*/


/*
Complete                    comparison table
Feature	                    array	vector	list
Size	                    Fixed	Dynamic	Dynamic
Memory                      Contiguous	Contiguous	Non-contiguous
Random access	            Yes	Yes	No
Access by index	            Yes	Yes	No
Insert at beginning 	    O(n)	O(n)	O(1)
Insert at end	            O(1)	Amortized O(1)	O(1)
Insert in middle	        O(n)	O(n)	O(1)*
Delete from beginning	    O(n)	O(n)	O(1)
Delete from end	            O(1)	O(1)	O(1)
*/




int main9() {

    std::vector<int> numbers = {10, 20, 30, 40};

    std::vector<int>::iterator it;

    for (it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }

    return 0;
}

/*
Function	Meaning
begin()	Iterator to first element
end()	Iterator past the last element
rbegin()	Reverse iterator to last element
rend()	Reverse iterator before first element*/

//normal approach  vector<int>::iterator it;
//moder cpp approach   auto it = numbers.begin();

//range based loop
/*
for (const auto& num : numbers) {
    cout << num << " ";
}
*/

//but there is extra advantage in for_each loop
//example 
/*
#include <vector>
#include <algorithm>
#include <execution> // Parallel policy ke liye

int main() {
    std::vector<int> bigData(1000000, 5);

    // Yeh automatic multiple CPU cores par parallel chalega!
    std::for_each(std::execution::par, bigData.begin(), bigData.end(), [](int& n) {
        n *= 2;
    });
    return 0;
}
//here , see, parrallel execution, but in normal not work 
*/


//how to you handle, error

/*                  std::exception  (defined in <exception>)
                   /          \
                  /            \
      std::logic_error      std::runtime_error
       ├── invalid_argument  ├── range_error
       ├── domain_error      ├── overflow_error
       ├── length_error      └── underflow_error
       └── out_of_range
*/

/* #include <stdexcept>
try {
    cout << arr.at(5);
}
catch (const std::out_of_range& e) {
    cout << "Error: " << e.what();
}
*/

// try {
//   v1.at(15) = 100;
// }catch (std::out_of_range oe) {
//   std::cerr << oe.what() << "\n";
// }

//also search about - boundary behavior of these stl, array, vector, list


//go to this link -> https://chatgpt.com/share/6b20e81c-3ebc-83ee-ac89-a038ecec6a54

int main(){
    std::array<int, 0> arr ;

    std::cout << arr[0];

    return 0;
}


//list
// auto it = numbers.begin();

// advance(it, 1);

// cout << *it;  // 20  for accessing, you can not do list[]