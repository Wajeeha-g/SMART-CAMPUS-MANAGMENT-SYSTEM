#ifndef STUDENT_H
#define STUDENT_H

/**
 * @file Student.h
 * @brief Student class derived from Person
 *
 * OOP Concepts: Single Inheritance, Encapsulation, Runtime Polymorphism
 */

#include "Person.h"
#include <string>
using namespace std;

// Forward declaration
class Course;

class Student : public Person {
protected:
    string rollNo;
    int    semester;
    double gpa;
    Course* enrolledCourses[10];  // max 10 courses
    int     courseCount;

public:
    // Constructors
    Student();
    Student(string name, string cnic, int age, string contact,
            string rollNo, int semester, double gpa);

    // Override pure virtual
    void displayInfo() const override;

    // Student-specific methods
    string calculateGrade() const;
    bool   enrollInCourse(Course* c);

    // Getters
    string getRollNo()   const { return rollNo; }
    int    getSemester() const { return semester; }
    double getGPA()      const { return gpa; }
    int    getCourseCount() const { return courseCount; }
    Course* getCourse(int i) const { return enrolledCourses[i]; }

    // Setters
    void setRollNo(const string& r)  { rollNo = r; }
    void setSemester(int s)          { semester = s; }
    void setGPA(double g)            { gpa = g; }
};

// ── Multi-level Inheritance: GradStudent : Student : Person ──
class GradStudent : public Student {
private:
    string thesisTitle;
    string supervisor;

public:
    GradStudent();
    GradStudent(string name, string cnic, int age, string contact,
                string rollNo, int semester, double gpa,
                string thesisTitle, string supervisor);

    void displayInfo() const override;

    string getThesisTitle()  const { return thesisTitle; }
    string getSupervisor()   const { return supervisor; }
    void   setThesisTitle(const string& t) { thesisTitle = t; }
    void   setSupervisor(const string& s)  { supervisor = s; }
};

#endif // STUDENT_H
