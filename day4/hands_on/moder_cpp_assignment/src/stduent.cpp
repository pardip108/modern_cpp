
#include "../include/Student.h"
#include <iostream>

Student::Student(int id, const std::string& name, double marks)
    : id(id), name(name), marks(marks) {
}

bool Student::isPassed() const {
    return marks >= 40;
}

void Student::display() const {

    std::cout << "ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Marks: " << marks << std::endl;

    if (isPassed()) {
        std::cout << "Result: Pass\n";
    } else {
        std::cout << "Result: Fail\n";
    }
}