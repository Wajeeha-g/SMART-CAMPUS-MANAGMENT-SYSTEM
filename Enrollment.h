#ifndef ENROLLMENT_H
#define ENROLLMENT_H

/**
 * @file Enrollment.h
 * @brief Enrollment class linking Student and Course
 */

#include "../person/Student.h"
#include "Course.h"
#include <string>
using namespace std;

class Enrollment {
private:
    Student* student;
    Course*  course;
    string   enrollmentDate;
    double   grade;

public:
    Enrollment();
    Enrollment(Student* s, Course* c, string date);

    void   setGrade(double g) { grade = g; }
    double getGrade()   const { return grade; }
    Student* getStudent() const { return student; }
    Course*  getCourse()  const { return course; }
    string   getDate()    const { return enrollmentDate; }

    void displayEnrollment() const;
};

#endif // ENROLLMENT_H
