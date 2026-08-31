/**
 * @file Faculty.cpp
 * @brief Implementation of Faculty class
 */

#include "Faculty.h"
#include <iostream>
using namespace std;

Faculty::Faculty()
    : Person("Unknown", "00000-0000000-0", 0, "N/A"),
      employeeID("E000"), department("N/A"), designation("Lecturer"), courseCount(0) {}

Faculty::Faculty(string name, string cnic, int age, string contact,
                 string employeeID, string department, string designation)
    : Person(name, cnic, age, contact),
      employeeID(employeeID), department(department),
      designation(designation), courseCount(0) {}

void Faculty::displayInfo() const {
    cout << "========================================" << endl;
    cout << "  [FACULTY RECORD]" << endl;
    cout << "  Name        : " << name        << endl;
    cout << "  Employee ID : " << employeeID  << endl;
    cout << "  CNIC        : " << cnic        << endl;
    cout << "  Age         : " << age         << endl;
    cout << "  Contact     : " << contact     << endl;
    cout << "  Department  : " << department  << endl;
    cout << "  Designation : " << designation << endl;
    cout << "  Courses     : ";
    if (courseCount == 0) {
        cout << "None assigned" << endl;
    } else {
        for (int i = 0; i < courseCount; i++)
            cout << assignedCourses[i] << (i < courseCount-1 ? ", " : "");
        cout << endl;
    }
    cout << "========================================" << endl;
}

void Faculty::assignCourse(const string& courseName) {
    if (courseCount < 5)
        assignedCourses[courseCount++] = courseName;
}
