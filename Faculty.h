#ifndef FACULTY_H
#define FACULTY_H

/**
 * @file Faculty.h
 * @brief Faculty class derived from Person
 *
 * OOP Concepts: Single Inheritance, Encapsulation, Polymorphism
 */

#include "Person.h"
using namespace std;

class Faculty : public Person {
private:
    string employeeID;
    string department;
    string designation;
    string assignedCourses[5];
    int    courseCount;

public:
    Faculty();
    Faculty(string name, string cnic, int age, string contact,
            string employeeID, string department, string designation);

    void displayInfo() const override;
    void assignCourse(const string& courseName);

    // Getters
    string getEmployeeID()   const { return employeeID; }
    string getDepartment()   const { return department; }
    string getDesignation()  const { return designation; }

    // Setters
    void setEmployeeID(const string& id)  { employeeID = id; }
    void setDepartment(const string& d)   { department = d; }
    void setDesignation(const string& d)  { designation = d; }
};

#endif // FACULTY_H
