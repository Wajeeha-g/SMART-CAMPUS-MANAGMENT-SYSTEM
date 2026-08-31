#ifndef STAFF_H
#define STAFF_H

/**
 * @file Staff.h
 * @brief Staff class derived from Person
 *
 * OOP Concepts: Single Inheritance, Encapsulation, Polymorphism
 */

#include "Person.h"
using namespace std;

class Staff : public Person {
private:
    string staffID;
    string role;
    double salary;

public:
    Staff();
    Staff(string name, string cnic, int age, string contact,
          string staffID, string role, double salary);

    void displayInfo() const override;

    // Getters
    string getStaffID() const { return staffID; }
    string getRole()    const { return role; }
    double getSalary()  const { return salary; }

    // Setters
    void setStaffID(const string& id) { staffID = id; }
    void setRole(const string& r)     { role = r; }
    void setSalary(double s)          { salary = s; }
};

#endif // STAFF_H
