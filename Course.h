#ifndef COURSE_H
#define COURSE_H

/**
 * @file Course.h
 * @brief Course class with operator overloading
 *
 * OOP Concepts: Encapsulation, Operator Overloading (==, <<, +),
 *               Friend Functions, Aggregation (Faculty*)
 */

#include <string>
#include <iostream>
using namespace std;

// Forward declarations
class Faculty;
class Student;

class Course {
private:
    string  courseCode;
    string  courseName;
    int     creditHours;
    Faculty* instructor;       // Aggregation: Course holds Faculty*
    int     maxCapacity;
    int     enrolledCount;
    Student* enrolledStudents[50];
    Student* waitingList[20];
    int     waitingCount;

public:
    Course();
    Course(string courseCode, string courseName, int creditHours,
           int maxCapacity, Faculty* instructor = nullptr);

    // Enroll a student (throws CapacityExceededException)
    void enrollStudent(Student* s);
    void addToWaitingList(Student* s);

    // Getters
    string   getCourseCode()    const { return courseCode; }
    string   getCourseName()    const { return courseName; }
    int      getCreditHours()   const { return creditHours; }
    Faculty* getInstructor()    const { return instructor; }
    int      getMaxCapacity()   const { return maxCapacity; }
    int      getEnrolledCount() const { return enrolledCount; }
    int      getWaitingCount()  const { return waitingCount; }
    Student* getWaitingStudent(int i) const { return waitingList[i]; }

    // Setters
    void setInstructor(Faculty* f) { instructor = f; }

    // ── Operator Overloading ──────────────────────────────────
    // == : compare by course code
    bool operator==(const Course& other) const;

    // + : merge two waiting lists into one array (returns count)
    int mergeWaitingLists(const Course& other, Student* result[], int maxSize) const;

    // << : stream insertion (friend function)
    friend ostream& operator<<(ostream& os, const Course& c);
};

#endif // COURSE_H
