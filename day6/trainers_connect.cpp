/*
Complete a C++11/14 resource-owning-class activity covering Rule of Zero/Three/Five and move semantics,
 integrated with earlier OOP, callable and container concepts.
*/


/*
1. Understand the concepts first
Suppose we create a class that dynamically allocates memory using new.*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

class Buffer1 {
private:
    int* data;
    int size;

public:
    Buffer1(int s) {
        size = s;
        data = new int[size];
    }

    ~Buffer1() {
        delete[] data;
    }
};

int main1(){
    Buffer1 b1(4);
    Buffer1 b2 = b1;
    return 0;

}

/*
By default, C++ performs a shallow copy of the pointer. Both objects point to the same memory.

When both destructors execute, the same memory gets deleted twice.

To solve these problems, C++ provides three important rules.

*/

/*

2. Rule of Zero

Don't manually implement special member functions if your class uses resource-managing members such as std::vector, std::string or smart pointers.
*/

class Buffer {
    std::vector<int> data;

public:
    Buffer(int size) : data(size) {}
};


/*
Rule of Three

If your class manually manages a resource and needs one of these three functions, it generally needs all three:
1. Destructor
2. Copy constructor
3. Copy assignment operator
*/


/*
Rule of Five

C++11 introduced move semantics. The Rule of Five adds two more functions:
1. Destructor
2. Copy constructor
3. Copy assignment operator
4. Move constructor
5. Move assignment operator
*/


/*
3. Important: Move semantics
Copying means creating a separate resource for the new object.

Moving means transferring ownership of an existing resource from one object to another.
*/

// Buffer b1(100);

// // Copy
// Buffer b2 = b1;

// // Move
// Buffer b3 = std::move(b1);

/*After moving, b3 owns the resource. b1 remains valid but is in a moved-from state.

std::move() itself does not move anything. It converts an expression into an rvalue reference, allowing a move constructor or move assignment operator to be selected.*/

//Nahi, sirf std::move() syntax ko move semantics nahi bolte—balki is poore concept (jisme 3 cheezein milkar kaam karti hain) ko "Move Semantics" kehte hain.

/*
Move Semantics Kin 3 Cheezon Se Milkar Banta Hai?

1. Rvalue Reference (&&):
Yeh ek special reference hai (jaise int&& ya Buffer&&) jo sirf temporary ya move hone wale objects ko pakadta hai.
2. Move Constructor & Move Assignment Operator (Class(Class&&)):
Yeh wo asli functions hain jo resource transfer karte hain (yani purane object ka pointer naye object ko dete hain aur purane ko nullptr kar dete hain).
3. std::move() (Sirf Ek Signal / Permission):
std::move(a) khud kuch bhi move nahi karta! Yeh bas compiler ko ek permission slip deta hai: "Main ab a ko use nahi karunga, toh tum iska data copy karne ke bajaye iska Move Constructor chala kar chura sakte ho."
*/

/*
We will also integrate:
- Encapsulation and constructors (OOP).
- Lambda expressions (callables).
- std::vector (containers).
- std::for_each (STL algorithms).
- std::move (move semantics).
*/





// ======================================
// 1. RULE OF ZERO
// ======================================

class RuleZeroBuffer {
private:
    std::vector<int> data;

public:
    RuleZeroBuffer(int size) : data(size, 0) {
        std::cout << "RuleZeroBuffer created\n";
    }

    void set(int index, int value) {
        if (index >= 0 && index < data.size()) {
            data[index] = value;
        }
    }

    void display() const {
        for (int value : data) {
            std::cout << value << " ";
        }
        std::cout << '\n';
    }
};


// ======================================
// 2. RULE OF THREE
// ======================================

class RuleThreeBuffer {
private:
    int* data;
    int size;

public:
    // Constructor
    RuleThreeBuffer(int s) : size(s) {
        data = new int[size]{};
        std::cout << "Constructor called\n";
    }

    // Destructor
    ~RuleThreeBuffer() {
        delete[] data;
        std::cout << "Destructor called\n";
    }

    // Copy constructor
    RuleThreeBuffer(const RuleThreeBuffer& other)
        : size(other.size) {

        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }

        std::cout << "Copy constructor called\n";
    }

    // Copy assignment operator
    RuleThreeBuffer& operator=(const RuleThreeBuffer& other) {

        if (this != &other) {
            int* newData = new int[other.size];

            for (int i = 0; i < other.size; i++) {
                newData[i] = other.data[i];
            }

            delete[] data;

            data = newData;
            size = other.size;
        }

        std::cout << "Copy assignment called\n";
        return *this;
    }

    void set(int index, int value) {
        if (index >= 0 && index < size) {
            data[index] = value;
        }
    }

    void display() const {
        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << '\n';
    }
};


// ======================================
// 3. RULE OF FIVE
// ======================================

class RuleFiveBuffer {
private:
    int* data;
    int size;

public:
    // Constructor
    RuleFiveBuffer(int s) : size(s) {
        data = new int[size]{};
        std::cout << "Constructor called\n";
    }

    // Destructor
    ~RuleFiveBuffer() {
        delete[] data;
        std::cout << "Destructor called\n";
    }

    // Copy constructor
    RuleFiveBuffer(const RuleFiveBuffer& other)
        : size(other.size) {

        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }

        std::cout << "Copy constructor called\n";
    }

    // Copy assignment
    RuleFiveBuffer& operator=(const RuleFiveBuffer& other) {

        if (this != &other) {
            int* newData = new int[other.size];

            for (int i = 0; i < other.size; i++) {
                newData[i] = other.data[i];
            }

            delete[] data;

            data = newData;
            size = other.size;
        }

        std::cout << "Copy assignment called\n";
        return *this;
    }

    // Move constructor
    RuleFiveBuffer(RuleFiveBuffer&& other) noexcept
        : data(other.data), size(other.size) {

        other.data = nullptr;
        other.size = 0;

        std::cout << "Move constructor called\n";
    }

    // Move assignment
    RuleFiveBuffer& operator=(RuleFiveBuffer&& other) noexcept {

        if (this != &other) {
            delete[] data;

            data = other.data;
            size = other.size;

            other.data = nullptr;
            other.size = 0;
        }

        std::cout << "Move assignment called\n";
        return *this;
    }

    void set(int index, int value) {
        if (data != nullptr && index >= 0 && index < size) {
            data[index] = value;
        }
    }

    void display() const {
        if (data == nullptr) {
            std::cout << "Empty buffer\n";
            return;
        }

        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }

        std::cout << '\n';
    }
};


// ======================================
// MAIN FUNCTION
// ======================================

int main6() {

    std::cout << "\n--- RULE OF ZERO ---\n";

    RuleZeroBuffer zero(3);
    zero.set(0, 10);
    zero.set(1, 20);
    zero.set(2, 30);

    RuleZeroBuffer zeroCopy = zero;

    zero.display();
    zeroCopy.display();


    std::cout << "\n--- RULE OF THREE ---\n";

    RuleThreeBuffer first(3);
    first.set(0, 100);
    first.set(1, 200);
    first.set(2, 300);

    // Copy constructor
    RuleThreeBuffer second = first;

    second.set(0, 999);

    std::cout << "Original: ";
    first.display();

    std::cout << "Copied: ";
    second.display();

    // Copy assignment
    RuleThreeBuffer third(2);
    third = first;


    std::cout << "\n--- RULE OF FIVE ---\n";

    RuleFiveBuffer a(3);
    a.set(0, 10);
    a.set(1, 20);
    a.set(2, 30);

    // Copy constructor
    RuleFiveBuffer b = a;

    // Move constructor
    RuleFiveBuffer c = std::move(a);

    std::cout << "Moved-from object: ";
    a.display();

    std::cout << "Destination object: ";
    c.display();

    // Move assignment
    RuleFiveBuffer d(2);
    d = std::move(c);

    std::cout << "After move assignment: ";
    d.display();


    std::cout << "\n--- CONTAINER AND CALLABLE ---\n";

    std::vector<RuleFiveBuffer> buffers;

    buffers.emplace_back(3);
    buffers.emplace_back(4);

    // Lambda callable
    auto printBuffer = [](const RuleFiveBuffer& buffer) {
        buffer.display();
    };

    std::for_each(
        buffers.begin(),
        buffers.end(),
        printBuffer
    );

    std::cout << "\nProgram completed\n";

    return 0;
}


int main5(){

    int x  =234;
    int y = 34;

    // int add(){
    //     return x +y; //error dega you because nested method allow nahi h
    // }

    // std::cout<<add();
    return 0;
}

/*

[] ke Common Ways:


Syntax	Matlab	Example
[]	    Kuch bhi capture nahi (sirf apne parameters use karega).	    [](int x) { return x * 2; }
[x]	    Variable x ko by value (copy) andar layega (read-only).	        [prefix](const auto& b) { std::cout << prefix; b.display(); }
[&x]	Variable x ko by reference andar layega (modify kar sakte ho).	[&count](const auto& b) { count++; b.display(); }
[=]	    Bahar ke saare variables ko by value (copy) capture karega.	    [=]() { std::cout << a + b; }
[&]	    Bahar ke saare variables ko by reference capture karega.	    [&]() { a++; b++; }
[this]	Class ke member variables/functions ko access karne ke liye.	[this]() { this->display(); }

*/

//also learn about 5 types of collable