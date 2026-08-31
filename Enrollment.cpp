/**
 * @file Enrollment.cpp
 * @brief Implementation of Enrollment class
 */

#include "Enrollment.h"
#include <iostream>
using namespace std;

Enrollment::Enrollment()
    : student(nullptr), course(nullptr), enrollmentDate("N/A"), grade(0.0) {}

Enrollment::Enrollment(Student* s, Course* c, string date)
    : student(s), course(c), enrollmentDate(date), grade(0.0) {}

void Enrollment::displayEnrollment() const {
    cout << "  Student : " << (student ? student->getName() : "N/A") << endl;
    cout << "  Course  : " << (course  ? course->getCourseName() : "N/A") << endl;
    cout << "  Date    : " << enrollmentDate << endl;
    cout << "  Grade   : " << grade << endl;
}
