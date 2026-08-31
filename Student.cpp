/**
 * @file Student.cpp
 * @brief Implementation of Student and GradStudent classes
 *
 * OOP Concepts: Single Inheritance, Multi-level Inheritance,
 *               Runtime Polymorphism, Encapsulation
 */

#include "Student.h"
#include <iostream>
using namespace std;

// ── Student ──────────────────────────────────────────────────

Student::Student()
    : Person("Unknown", "00000-0000000-0", 0, "N/A"),
      rollNo("000"), semester(1), gpa(0.0), courseCount(0) {
    for (int i = 0; i < 10; i++) enrolledCourses[i] = nullptr;
}

Student::Student(string name, string cnic, int age, string contact,
                 string rollNo, int semester, double gpa)
    : Person(name, cnic, age, contact),
      rollNo(rollNo), semester(semester), gpa(gpa), courseCount(0) {
    for (int i = 0; i < 10; i++) enrolledCourses[i] = nullptr;
}

void Student::displayInfo() const {
    cout << "========================================" << endl;
    cout << "  [STUDENT RECORD]" << endl;
    cout << "  Name     : " << name     << endl;
    cout << "  Roll No  : " << rollNo   << endl;
    cout << "  CNIC     : " << cnic     << endl;
    cout << "  Age      : " << age      << endl;
    cout << "  Contact  : " << contact  << endl;
    cout << "  Semester : " << semester << endl;
    cout << "  GPA      : " << gpa      << endl;
    cout << "  Grade    : " << calculateGrade() << endl;
    cout << "========================================" << endl;
}

string Student::calculateGrade() const {
    if (gpa >= 3.7) return "A  (Excellent)";
    if (gpa >= 3.3) return "A- (Very Good)";
    if (gpa >= 3.0) return "B+ (Good)";
    if (gpa >= 2.7) return "B  (Above Average)";
    if (gpa >= 2.3) return "B- (Average)";
    if (gpa >= 2.0) return "C  (Satisfactory)";
    return "F  (Fail)";
}

bool Student::enrollInCourse(Course* c) {
    if (courseCount >= 10) return false;
    enrolledCourses[courseCount++] = c;
    return true;
}

// ── GradStudent ───────────────────────────────────────────────

GradStudent::GradStudent()
    : Student(), thesisTitle("N/A"), supervisor("N/A") {}

GradStudent::GradStudent(string name, string cnic, int age, string contact,
                         string rollNo, int semester, double gpa,
                         string thesisTitle, string supervisor)
    : Student(name, cnic, age, contact, rollNo, semester, gpa),
      thesisTitle(thesisTitle), supervisor(supervisor) {}

void GradStudent::displayInfo() const {
    cout << "========================================" << endl;
    cout << "  [GRADUATE STUDENT RECORD]" << endl;
    cout << "  Name        : " << name        << endl;
    cout << "  Roll No     : " << rollNo      << endl;
    cout << "  CNIC        : " << cnic        << endl;
    cout << "  Age         : " << age         << endl;
    cout << "  Contact     : " << contact     << endl;
    cout << "  Semester    : " << semester    << endl;
    cout << "  GPA         : " << gpa         << endl;
    cout << "  Grade       : " << calculateGrade() << endl;
    cout << "  Thesis      : " << thesisTitle << endl;
    cout << "  Supervisor  : " << supervisor  << endl;
    cout << "========================================" << endl;
}
