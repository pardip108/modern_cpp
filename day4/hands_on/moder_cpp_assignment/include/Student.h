
#ifndef STUDENT_H
#define STUDENT_H


#include <string>

/**
 * @brief Represents a student.
 * 
 * Stores student information and provide.
 * functions to calculate and display details.
 */

class Student{
private
    int id;
    std::string name;
    double marks;
public:
    /** 
    * @brief Constructs a student object.
    * @param id Student ID.
    * @param name Student name.
    * @param marks Student marks.
    */
    Student(int id, const std::string& name, double marks);

    /**
     * @brief calculates the student's result.
     * @return true if marks are 40 or above.
     */
    bool isPassed() const;

    /**
     * @brief display student information.
     */
    void display() const;

};


#endif