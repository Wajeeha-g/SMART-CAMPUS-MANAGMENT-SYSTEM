#ifndef REPORTS_H
#define REPORTS_H

/**
 * @file Reports.h
 * @brief Reporting and Utility functions for SCMS
 *
 * OOP Concepts: Reporting Functions, Sorting & Searching,
 *               Memory Management, std::sort with custom comparators
 */

#include "../person/Student.h"
#include "../person/Faculty.h"
#include "../course/Course.h"
#include "../library/Library.h"
#include "../finance/FeeRecord.h"
#include "../hostel/HostelManager.h"
#include <string>
#include <algorithm>
#include <fstream>
using namespace std;

// ── Utility Functions ─────────────────────────────────────────
namespace Utils {
    // String formatting
    string toUpperCase(string s);
    string centerText(const string& text, int width);
    string repeatChar(char c, int n);

    // Input validation
    bool isValidGPA(double gpa);
    bool isValidCNIC(const string& cnic);

    // Date utility
    string getCurrentDate();

    // Print separator line
    void printLine(char c = '=', int width = 50);
}

// ── Report Functions ──────────────────────────────────────────
namespace Reports {
    // Sort students array by GPA (descending)
    void sortStudentsByGPA(Student* students[], int count);

    // Sort students by name (alphabetical)
    void sortStudentsByName(Student* students[], int count);

    // Search student by roll number
    Student* findStudentByRoll(Student* students[], int count, const string& rollNo);

    // Print all students info using polymorphism
    void printAllPersons(Person* persons[], int count);

    // Campus-wide consolidated report (text)
    void generateCampusReport(
        Student* students[], int sCount,
        Faculty* faculty[],  int fCount,
        Course*  courses[],  int cCount,
        Library& library,
        HostelManager& hostel
    );

    // Save report to file
    void saveReportToFile(
        const string& filename,
        Student* students[], int sCount,
        Faculty* faculty[],  int fCount,
        Course*  courses[],  int cCount
    );
}

#endif // REPORTS_H
