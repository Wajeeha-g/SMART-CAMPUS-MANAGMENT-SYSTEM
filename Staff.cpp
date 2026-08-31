/**
 * @file Staff.cpp
 * @brief Implementation of Staff class
 */

#include "Staff.h"
#include <iostream>
using namespace std;

Staff::Staff()
    : Person("Unknown", "00000-0000000-0", 0, "N/A"),
      staffID("S000"), role("N/A"), salary(0.0) {}

Staff::Staff(string name, string cnic, int age, string contact,
             string staffID, string role, double salary)
    : Person(name, cnic, age, contact),
      staffID(staffID), role(role), salary(salary) {}

void Staff::displayInfo() const {
    cout << "========================================" << endl;
    cout << "  [STAFF RECORD]"        << endl;
    cout << "  Name     : " << name    << endl;
    cout << "  Staff ID : " << staffID << endl;
    cout << "  CNIC     : " << cnic    << endl;
    cout << "  Age      : " << age     << endl;
    cout << "  Contact  : " << contact << endl;
    cout << "  Role     : " << role    << endl;
    cout << "  Salary   : Rs. " << salary << endl;
    cout << "========================================" << endl;
}
