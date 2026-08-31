/**
 * @file Course.cpp
 * @brief Implementation of Course class
 *
 * OOP Concepts: Encapsulation, Operator Overloading, Friend Functions,
 *               Custom Exception Handling
 */

#include "Course.h"
#include "../person/Faculty.h"
#include "../person/Student.h"
#include "../utils/Exceptions.h"
#include <iostream>
using namespace std;

Course::Course()
    : courseCode("N/A"), courseName("N/A"), creditHours(3),
      instructor(nullptr), maxCapacity(30), enrolledCount(0), waitingCount(0) {
    for (int i = 0; i < 50; i++) enrolledStudents[i] = nullptr;
    for (int i = 0; i < 20; i++) waitingList[i] = nullptr;
}

Course::Course(string courseCode, string courseName, int creditHours,
               int maxCapacity, Faculty* instructor)
    : courseCode(courseCode), courseName(courseName), creditHours(creditHours),
      instructor(instructor), maxCapacity(maxCapacity),
      enrolledCount(0), waitingCount(0) {
    for (int i = 0; i < 50; i++) enrolledStudents[i] = nullptr;
    for (int i = 0; i < 20; i++) waitingList[i] = nullptr;
}

void Course::enrollStudent(Student* s) {
    if (enrolledCount >= maxCapacity)
        throw CapacityExceededException(courseName);
    enrolledStudents[enrolledCount++] = s;
}

void Course::addToWaitingList(Student* s) {
    if (waitingCount < 20)
        waitingList[waitingCount++] = s;
}

// ── Operator Overloading ──────────────────────────────────────

bool Course::operator==(const Course& other) const {
    return courseCode == other.courseCode;
}

int Course::mergeWaitingLists(const Course& other, Student* result[], int maxSize) const {
    int idx = 0;
    for (int i = 0; i < waitingCount && idx < maxSize; i++)
        result[idx++] = waitingList[i];
    for (int i = 0; i < other.waitingCount && idx < maxSize; i++)
        result[idx++] = other.waitingList[i];
    return idx;
}

// Friend function: operator<<
ostream& operator<<(ostream& os, const Course& c) {
    os << "--------------------------------------------\n";
    os << "  Course Code  : " << c.courseCode   << "\n";
    os << "  Course Name  : " << c.courseName   << "\n";
    os << "  Credit Hours : " << c.creditHours  << "\n";
    os << "  Max Capacity : " << c.maxCapacity  << "\n";
    os << "  Enrolled     : " << c.enrolledCount << "\n";
    if (c.instructor)
        os << "  Instructor   : " << c.instructor->getName() << "\n";
    else
        os << "  Instructor   : TBA\n";
    os << "--------------------------------------------\n";
    return os;
}
