/**
 * @file Reports.cpp
 * @brief Implementation of Reporting and Utility functions
 *
 * OOP Concepts: Sorting (std::sort, custom comparator), Searching,
 *               Runtime Polymorphism, Memory Management, File I/O
 */

#include "Reports.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <cctype>
using namespace std;

// ── Utils ─────────────────────────────────────────────────────

string Utils::toUpperCase(string s) {
    for (char& c : s) c = toupper(c);
    return s;
}

string Utils::centerText(const string& text, int width) {
    int padding = (width - (int)text.size()) / 2;
    if (padding < 0) padding = 0;
    return string(padding, ' ') + text;
}

string Utils::repeatChar(char c, int n) {
    return string(n, c);
}

bool Utils::isValidGPA(double gpa) {
    return gpa >= 0.0 && gpa <= 4.0;
}

bool Utils::isValidCNIC(const string& cnic) {
    // Format: XXXXX-XXXXXXX-X (15 chars with dashes)
    return cnic.size() == 15 && cnic[5] == '-' && cnic[13] == '-';
}

string Utils::getCurrentDate() {
    return "2025-01-01";  // Static for demo; use <ctime> for real date
}

void Utils::printLine(char c, int width) {
    cout << string(width, c) << endl;
}

// ── Reports ───────────────────────────────────────────────────

void Reports::sortStudentsByGPA(Student* students[], int count) {
    // Bubble sort (manual — to show loops as required)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j]->getGPA() < students[j+1]->getGPA()) {
                Student* tmp   = students[j];
                students[j]   = students[j+1];
                students[j+1] = tmp;
            }
        }
    }
    cout << "  Students sorted by GPA (descending)." << endl;
}

void Reports::sortStudentsByName(Student* students[], int count) {
    // std::sort with lambda comparator
    sort(students, students + count,
         [](Student* a, Student* b) {
             return a->getName() < b->getName();
         });
    cout << "  Students sorted by name (A-Z)." << endl;
}

Student* Reports::findStudentByRoll(Student* students[], int count, const string& rollNo) {
    // Linear search
    for (int i = 0; i < count; i++)
        if (students[i]->getRollNo() == rollNo)
            return students[i];
    return nullptr;
}

void Reports::printAllPersons(Person* persons[], int count) {
    cout << "\n  ===== ALL PERSONS (" << count << ") =====" << endl;
    for (int i = 0; i < count; i++)
        if (persons[i]) persons[i]->displayInfo();  // Runtime polymorphism
}

void Reports::generateCampusReport(
    Student* students[], int sCount,
    Faculty* faculty[],  int fCount,
    Course*  courses[],  int cCount,
    Library& library,
    HostelManager& hostel)
{
    Utils::printLine('=', 60);
    cout << Utils::centerText("SMART CAMPUS MANAGEMENT SYSTEM", 60) << endl;
    cout << Utils::centerText("HITEC UNIVERSITY TAXILA", 60)        << endl;
    cout << Utils::centerText("CAMPUS STATUS REPORT", 60)           << endl;
    Utils::printLine('=', 60);

    cout << "\n  Total Students : " << sCount << endl;
    cout << "  Total Faculty  : " << fCount << endl;
    cout << "  Total Courses  : " << cCount << endl;

    cout << "\n--- STUDENT RECORDS ---" << endl;
    for (int i = 0; i < sCount; i++)
        students[i]->displayInfo();

    cout << "\n--- FACULTY RECORDS ---" << endl;
    for (int i = 0; i < fCount; i++)
        faculty[i]->displayInfo();

    cout << "\n--- COURSE RECORDS ---" << endl;
    for (int i = 0; i < cCount; i++)
        cout << *courses[i];

    library.displayCatalog();
    hostel.generateReport();

    Utils::printLine('=', 60);
    cout << "  End of Report" << endl;
    Utils::printLine('=', 60);
}

void Reports::saveReportToFile(
    const string& filename,
    Student* students[], int sCount,
    Faculty* faculty[],  int fCount,
    Course*  courses[],  int cCount)
{
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "  ERROR: Cannot write report to file." << endl;
        return;
    }
    file << "SMART CAMPUS MANAGEMENT SYSTEM - REPORT\n";
    file << "==========================================\n\n";

    file << "STUDENTS (" << sCount << "):\n";
    for (int i = 0; i < sCount; i++)
        file << "  " << students[i]->getRollNo()
             << " | " << students[i]->getName()
             << " | GPA: " << students[i]->getGPA() << "\n";

    file << "\nFACULTY (" << fCount << "):\n";
    for (int i = 0; i < fCount; i++)
        file << "  " << faculty[i]->getEmployeeID()
             << " | " << faculty[i]->getName()
             << " | " << faculty[i]->getDepartment() << "\n";

    file << "\nCOURSES (" << cCount << "):\n";
    for (int i = 0; i < cCount; i++)
        file << "  " << courses[i]->getCourseCode()
             << " | " << courses[i]->getCourseName()
             << " | Enrolled: " << courses[i]->getEnrolledCount() << "\n";

    file.close();
    cout << "  Report saved to: " << filename << endl;
}
