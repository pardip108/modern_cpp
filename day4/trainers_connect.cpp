//Member-list initialisation, uniform initialisation, in-class initialisation and value initialisation for objects.
//Compare the four forms and correct narrowing, order and uninitialised-state defects.


/*
C++ Modern Initialization
Today we will understand four important C++ initialization concepts:
1. Member-list initialization (Member Initializer List)
2. Uniform initialization
3. In-class initialization
4. Value initialization

*/

//1. Member-list initialization (Member Initializer List)
//A member initializer list is used to initialize class data members before the constructor body executes.

#include <iostream>
#include <string>

//normal cpp
class Student {
    std::string name;
    int age;

public:
    Student(std::string n, int a) {
        name = n;
        age = a;
    }

    void display() {
        std::cout << name << " " << age << std::endl;
    }
};

int main1() {
    Student s("Pradeep", 22);
    s.display();
    return 0;
}

//moder cpp approach
class Student2{
    std::string name;
    int age;
    const int id;
public:
    Student2(std::string n, int a, int id)
        :name(n), age(a), id(id){};  //member list initilization , only in constructor 
    
};

//else calling everything is same

/*
Why use it?
- Directly initializes data members.
- More efficient than assignment after initialization.
- Required for initializing const members.
- Required for initializing reference members.
- Required when a member has no default constructor.
*/


/*
2. Uniform Initialization {}  
Uniform initialization was introduced in C++11.

It allows us to initialize different types of variables and objects using curly braces {}.
*/

// Important: Narrowing conversion
// Uniform initialization prevents certain unsafe conversions.

// int x = 10.5;  // Allowed, decimal part lost

// int y{10.5};   // Compilation error


/*
3. In-class Initialization
In-class initialization means assigning default values directly when declaring data members inside a class.*/

class Student3 {

    int age{22};
    std::string name{"Pradeep"};

public:
    void display() {
        std::cout << name << " " << age << std::endl;
    }
};


/*
4. Value Initialization
Value initialization means initializing an object with {} or () in a way that gives its members default values or zero-initializes them, depending on the type and constructors.
*/


//Example 1: Built-in data types
int main3() {

    int a{};       // 0  // if you don't value initialization then by default garbage value come
    double b{};    // 0.0
    bool c{};      // false

    std::cout << a << std::endl;
    std::cout << b << std::endl;
    std::cout << c << std::endl;
    return 0;
}

//Example 2: Class objects


class Student4 {
public:
    int age;
    double marks;
};

int main9() {

    Student4 s{}; // bydefault zero aur default value initilize hoga, but if you don't give {} then garbage
    Student4 *s2 = new Student4();  // but in dynamic, all time bydefault value initilize hoga

    std::cout << s.age << std::endl;
    std::cout << s.marks << std::endl;
    return 0;
}




/*
C++ Modern Initialization – Comparison & Common Defects
Let's understand how to compare the four initialization techniques and identify three common defects:
1. Narrowing conversion defects
2. Initialization order defects
3. Uninitialized-state defects

Initialization	         Syntax	     Purpose
Member initializer list	: age(20)	Initialize class members through constructor
Uniform initialization	int age{20};	Initialize using curly braces
In-class initialization	int age{20}; inside class	Provide default member values
Value initialization	Student s{};	Initialize an object to its value-initialized state  

*/

/*

#include <iostream>
using namespace std;

class Student {
    // 3. In-class initialization
    int age{18};
    double marks{0.0};

public:
    // 1. Member initializer list
    Student(int a, double m)
        : age(a), marks(m) {
    }

    void display() {
        cout << age << " " << marks << endl;
    }
};

int main() {

    // 2. Uniform initialization
    int number{10};

    // 4. Value initialization
    Student s{};

    Student s1{22, 90.5};

    cout << number << endl;
    s.display();
    s1.display();
}

*/


/*
2. Defect 1: Narrowing conversion
Narrowing happens when a value is converted into a type that cannot represent the original value without losing information.
*/
int main6() {

    double price = 99.99;

    //int amount{price};  // Compilation error
    return 0;

}

//option 2 if you want to loose
//int amount = static_cast<int>(price);


/*
3. Defect 2: Initialization order
C++ initializes class members according to their declaration order, not the order in which they appear in the member initializer list.
*/


//incorrect code
class Student6 {

    int age;
    int year;

public:

    Student6() : year(2026), age(year) { //incorrect
    }

    void display() {
        std::cout << age << " " << year;
    }
};

int main7() {
    Student6 s;
    s.display();
    return 0;
}

/*
What's wrong?

The initializer list says:
1. Initialize year.
2. Initialize age.
But C++ follows declaration order:
1. age is declared first.
2. year is declared second.
Therefore, age(year) reads year before it has been initialized. This causes undefined behavior.
*/

/*
4. Defect 3: Uninitialized state
An uninitialized variable can contain an indeterminate value. Reading it can cause undefined behavior.

*/


class Employee {

    int id;
    double salary;

public:

    void display() {
        std::cout << id << " " << salary; //giving garbage value
    }
};

int main() {

    Employee e;

    e.display();
    return 0;
}
/*
Problem:
- id is not initialized.
- salary is not initialized.
- Reading these members is unsafe.
*/