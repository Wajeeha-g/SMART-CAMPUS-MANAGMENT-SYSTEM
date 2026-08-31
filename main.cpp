/** 
 * @file main.cpp
 * @brief Main entry point for Smart Campus Management System (SCMS)
 
 *
 * OOP Concepts Demonstrated: All 25 concepts integrated here.
 *   - Runtime Polymorphism via Person* array
 *   - Exception Handling (try/catch)
 *   - Static Members (Invoice counter)
 *   - Operator Overloading (<<, ==, -=)
 *   - File I/O (Library catalog save/load)
 *   - Multiple Inheritance (HostelManager)
 */

#include <iostream>
#include <stdexcept>
using namespace std;

#include "person/Person.h"
#include "person/Student.h"
#include "person/Faculty.h"
#include "person/Staff.h"
#include "course/Course.h"
#include "course/Enrollment.h"
#include "library/LibraryItem.h"
#include "library/Library.h"
#include "finance/FeeRecord.h"
#include "hostel/HostelManager.h"
#include "utils/Exceptions.h"
#include "utils/Reports.h"

// ── Global data arrays ────────────────────────────────────────
const int MAX = 50;

Student*    students[MAX];
Faculty*    faculty[MAX];
Staff*      staffArr[MAX];
Course*     courses[MAX];
Enrollment* enrollments[MAX];
FeeRecord*  feeRecords[MAX];

int sCount = 0, fCount = 0, stCount = 0;
int cCount = 0, eCount = 0, frCount = 0;

Library       library;
HostelManager hostelMgr;

// ── Helper: print menu header ─────────────────────────────────
void printHeader(const string& title) {
    cout << "\n" << string(50, '=') << endl;
    cout << "  " << title << endl;
    cout << string(50, '=') << endl;
}

// ── Seed demo data ────────────────────────────────────────────
void loadDemoData() {
    // Faculty
    faculty[fCount++] = new Faculty("Dr. Ahmad Ali",   "35202-1234567-1", 45, "0300-1111111",
                                    "F001", "Computer Science", "Professor");
    faculty[fCount++] = new Faculty("Ms. Sara Khan",   "35202-7654321-2", 35, "0300-2222222",
                                    "F002", "Mathematics",       "Lecturer");

    // Students
    students[sCount++] = new Student("Ali Hassan",   "35202-1111111-1", 20, "0300-3333333",
                                     "CS-101", 3, 3.8);
    students[sCount++] = new Student("Fatima Malik", "35202-2222222-2", 21, "0300-4444444",
                                     "CS-102", 4, 3.5);
    students[sCount++] = new Student("Umar Farooq",  "35202-3333333-3", 22, "0300-5555555",
                                     "CS-103", 5, 2.9);
    students[sCount++] = new GradStudent("Zara Ahmed", "35202-4444444-4", 24, "0300-6666666",
                                         "MS-001", 2, 3.9,
                                         "AI in Healthcare", "Dr. Ahmad Ali");

    // Staff
    staffArr[stCount++] = new Staff("Mr. Bilal", "35202-5555555-5", 30, "0300-7777777",
                                    "ST001", "Admin", 45000);

    // Courses
    courses[cCount++] = new Course("CS-104", "OOP with C++",   3, 3, faculty[0]);
    courses[cCount++] = new Course("CS-201", "Data Structures", 3, 3, faculty[0]);
    courses[cCount++] = new Course("MT-101", "Calculus",        3, 4, faculty[1]);

    // Assign courses to faculty
    faculty[0]->assignCourse("CS-104 OOP");
    faculty[0]->assignCourse("CS-201 Data Structures");
    faculty[1]->assignCourse("MT-101 Calculus");

    // Library
    library.addItem(new Book("B001", "C++ How to Program", "Deitel", 2020,
                             "978-0-13-528902-2", "Programming", 3));
    library.addItem(new Book("B002", "Clean Code", "Robert Martin", 2008,
                             "978-0-13-235088-4", "Software Engineering", 2));
    library.addItem(new Journal("J001", "IEEE Software", "IEEE", 2023,
                                "0740-7459", 40, 3));

    // Hostel
    hostelMgr.addBlock(HostelBlock("Boys Block A", 6));
    hostelMgr.addBlock(HostelBlock("Boys Block B", 4));

    cout << "  Demo data loaded successfully!" << endl;
}

// ── Cleanup ───────────────────────────────────────────────────
void cleanup() {
    for (int i = 0; i < sCount;  i++) { delete students[i];    students[i]  = nullptr; }
    for (int i = 0; i < fCount;  i++) { delete faculty[i];     faculty[i]   = nullptr; }
    for (int i = 0; i < stCount; i++) { delete staffArr[i];    staffArr[i]  = nullptr; }
    for (int i = 0; i < cCount;  i++) { delete courses[i];     courses[i]   = nullptr; }
    for (int i = 0; i < eCount;  i++) { delete enrollments[i]; enrollments[i]= nullptr; }
    for (int i = 0; i < frCount; i++) { delete feeRecords[i];  feeRecords[i] = nullptr; }
}

// ── Module Menus ──────────────────────────────────────────────

void modulePersons() {
    printHeader("MODULE 1 - PERSON HIERARCHY");
    cout << "  1. Display All Students\n";
    cout << "  2. Display All Faculty\n";
    cout << "  3. Display All Staff\n";
    cout << "  4. Add New Student\n";
    cout << "  5. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        printHeader("ALL STUDENTS");
        // Runtime Polymorphism via base pointer
        Person* persons[MAX];
        int pCount = 0;
        for (int i = 0; i < sCount; i++) persons[pCount++] = students[i];
        Reports::printAllPersons(persons, pCount);

    } else if (ch == 2) {
        printHeader("ALL FACULTY");
        for (int i = 0; i < fCount; i++) faculty[i]->displayInfo();

    } else if (ch == 3) {
        printHeader("ALL STAFF");
        for (int i = 0; i < stCount; i++) staffArr[i]->displayInfo();

    } else if (ch == 4) {
        printHeader("ADD NEW STUDENT");
        string name, cnic, contact, rollNo;
        int age, semester;
        double gpa;
        cout << "  Name     : "; getline(cin, name);
        cout << "  CNIC     : "; getline(cin, cnic);
        cout << "  Age      : "; cin >> age; cin.ignore();
        cout << "  Contact  : "; getline(cin, contact);
        cout << "  Roll No  : "; getline(cin, rollNo);
        cout << "  Semester : "; cin >> semester;
        cout << "  GPA      : "; cin >> gpa; cin.ignore();

        if (!Utils::isValidGPA(gpa)) {
            cout << "  Invalid GPA (must be 0.0 - 4.0)" << endl;
            return;
        }
        if (sCount < MAX) {
            students[sCount++] = new Student(name, cnic, age, contact, rollNo, semester, gpa);
            cout << "  Student added successfully!" << endl;
        }
    }
}

void moduleCourses() {
    printHeader("MODULE 2 - COURSE & ENROLLMENT");
    cout << "  1. Display All Courses\n";
    cout << "  2. Enroll Student in Course\n";
    cout << "  3. Compare Two Courses (== operator)\n";
    cout << "  4. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        printHeader("ALL COURSES");
        for (int i = 0; i < cCount; i++)
            cout << *courses[i];   // operator<<

    } else if (ch == 2) {
        printHeader("ENROLL STUDENT");
        cout << "  Available students:\n";
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName()
                 << " (" << students[i]->getRollNo() << ")\n";
        cout << "  Select student (number): "; int si; cin >> si; cin.ignore();

        cout << "  Available courses:\n";
        for (int i = 0; i < cCount; i++)
            cout << "  " << i+1 << ". " << courses[i]->getCourseName()
                 << " [" << courses[i]->getEnrolledCount()
                 << "/" << courses[i]->getMaxCapacity() << "]\n";
        cout << "  Select course (number): "; int ci; cin >> ci; cin.ignore();

        if (si >= 1 && si <= sCount && ci >= 1 && ci <= cCount) {
            try {
                courses[ci-1]->enrollStudent(students[si-1]);
                students[si-1]->enrollInCourse(courses[ci-1]);
                cout << "  Enrolled " << students[si-1]->getName()
                     << " in " << courses[ci-1]->getCourseName() << endl;
            } catch (CapacityExceededException& e) {
                cout << "  " << e.what() << endl;
                cout << "  Adding to waiting list instead..." << endl;
                courses[ci-1]->addToWaitingList(students[si-1]);
            }
        }

    } else if (ch == 3) {
        if (cCount >= 2) {
            bool equal = (*courses[0] == *courses[1]);
            cout << "  " << courses[0]->getCourseCode()
                 << (equal ? " == " : " != ")
                 << courses[1]->getCourseCode() << endl;
        }
    }
}

void moduleLibrary() {
    printHeader("MODULE 3 - LIBRARY SYSTEM");
    cout << "  1. Display Catalog\n";
    cout << "  2. Search Book by Title\n";
    cout << "  3. Issue Item\n";
    cout << "  4. Return Item\n";
    cout << "  5. Save Catalog to File\n";
    cout << "  6. Load Catalog from File\n";
    cout << "  7. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        library.displayCatalog();

    } else if (ch == 2) {
        cout << "  Enter title: "; string title; getline(cin, title);
        LibraryItem* item = library.searchByTitle(title);
        if (item) { cout << "  Found: "; item->displayItem(); }
        else       cout << "  Not found: '" << title << "'" << endl;

    } else if (ch == 3) {
        cout << "  Roll No : "; string roll; getline(cin, roll);
        cout << "  Item ID : "; string id;   getline(cin, id);
        try {
            library.issueItem(roll, id, Utils::getCurrentDate());
        } catch (ItemNotFoundException& e) {
            cout << "  " << e.what() << endl;
        }

    } else if (ch == 4) {
        cout << "  Roll No : "; string roll; getline(cin, roll);
        cout << "  Item ID : "; string id;   getline(cin, id);
        try {
            library.returnItem(roll, id);
        } catch (OverdueException& e) {
            cout << "  " << e.what() << endl;
        }

    } else if (ch == 5) {
        library.saveCatalog();
    } else if (ch == 6) {
        library.loadCatalog();
    }
}

void moduleFinance() {
    printHeader("MODULE 4 - FEE & FINANCE");
    cout << "  1. Create Fee Record\n";
    cout << "  2. Make Payment (-= operator)\n";
    cout << "  3. Display Fee Records\n";
    cout << "  4. Generate Invoice\n";
    cout << "  5. Demo Copy Constructor\n";
    cout << "  6. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        cout << "  Select student:\n";
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName() << endl;
        int si; cin >> si; cin.ignore();
        if (si >= 1 && si <= sCount && frCount < MAX) {
            feeRecords[frCount++] = new FeeRecord(
                students[si-1]->getName(), students[si-1]->getRollNo(),
                25000, 8000, 0);
            cout << "  Fee record created!" << endl;
        }

    } else if (ch == 2) {
        if (frCount == 0) { cout << "  No fee records." << endl; return; }
        for (int i = 0; i < frCount; i++)
            cout << "  " << i+1 << ". " << feeRecords[i]->getStudentName()
                 << " | Balance: Rs." << feeRecords[i]->getBalance() << endl;
        int idx; cout << "  Select record: "; cin >> idx; cin.ignore();
        double amt; cout << "  Payment amount: Rs."; cin >> amt; cin.ignore();
        if (idx >= 1 && idx <= frCount)
            *feeRecords[idx-1] -= amt;   // -= operator

    } else if (ch == 3) {
        for (int i = 0; i < frCount; i++) feeRecords[i]->displayFeeRecord();

    } else if (ch == 4) {
        Invoice inv("2025-01-01", 33000);
        inv.addItem("Semester Fee: Rs.25000");
        inv.addItem("Hostel Fee  : Rs.8000");
        cout << inv;   // operator<<
        cout << "  Total Invoices generated: " << Invoice::getInvoiceCounter() << endl;

    } else if (ch == 5) {
        if (frCount > 0) {
            FeeRecord copy(*feeRecords[0]);   // Copy constructor
            cout << "  Original record:" << endl;
            feeRecords[0]->displayFeeRecord();
            cout << "  Copied record:" << endl;
            copy.displayFeeRecord();
        } else {
            cout << "  Create a fee record first." << endl;
        }
    }
}

void moduleHostel() {
    printHeader("MODULE 5 - HOSTEL MANAGEMENT");
    cout << "  1. Allocate Room to Student\n";
    cout << "  2. Vacate Room\n";
    cout << "  3. View Occupancy Report\n";
    cout << "  4. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        cout << "  Select student:\n";
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName() << endl;
        int si; cin >> si; cin.ignore();
        if (si >= 1 && si <= sCount)
            hostelMgr.allocateRoom(students[si-1], 0);

    } else if (ch == 2) {
        cout << "  Select student:\n";
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName() << endl;
        int si; cin >> si; cin.ignore();
        if (si >= 1 && si <= sCount)
            hostelMgr.vacateRoom(students[si-1]);

    } else if (ch == 3) {
        hostelMgr.generateReport();
    }
}

void moduleReports() {
    printHeader("MODULE 6 - REPORTS & UTILITIES");
    cout << "  1. Full Campus Report\n";
    cout << "  2. Sort Students by GPA\n";
    cout << "  3. Sort Students by Name\n";
    cout << "  4. Find Student by Roll No\n";
    cout << "  5. Save Report to File\n";
    cout << "  6. Back\n";
    cout << "  Choice: ";
    int ch; cin >> ch;
    cin.ignore();

    if (ch == 1) {
        Reports::generateCampusReport(students, sCount, faculty, fCount,
                                      courses, cCount, library, hostelMgr);
    } else if (ch == 2) {
        Reports::sortStudentsByGPA(students, sCount);
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName()
                 << " | GPA: " << students[i]->getGPA() << endl;

    } else if (ch == 3) {
        Reports::sortStudentsByName(students, sCount);
        for (int i = 0; i < sCount; i++)
            cout << "  " << i+1 << ". " << students[i]->getName() << endl;

    } else if (ch == 4) {
        cout << "  Enter Roll No: "; string r; getline(cin, r);
        Student* found = Reports::findStudentByRoll(students, sCount, r);
        if (found) found->displayInfo();
        else       cout << "  Student not found." << endl;

    } else if (ch == 5) {
        Reports::saveReportToFile("data/campus_report.txt",
                                   students, sCount, faculty, fCount,
                                   courses, cCount);
    }
}

// ── Main ──────────────────────────────────────────────────────
int main() {
    cout << string(60, '*') << endl;
    cout << "   SMART CAMPUS MANAGEMENT SYSTEM (SCMS)" << endl;
    cout << string(60, '*') << endl;

    loadDemoData();

    int choice = 0;
    while (choice != 7) {
        printHeader("MAIN MENU");
        cout << "  1. Person Hierarchy   (Inheritance & Polymorphism)\n";
        cout << "  2. Course & Enrollment (Operator Overloading)\n";
        cout << "  3. Library System     (File I/O & Exceptions)\n";
        cout << "  4. Fee & Finance      (Static Members & Copy)\n";
        cout << "  5. Hostel Management  (Multiple Inheritance)\n";
        cout << "  6. Reports & Utilities (Sorting & Searching)\n";
        cout << "  7. Exit\n";
        cout << "  Choice: ";
        cin >> choice;
        cin.ignore();

        try {
            switch (choice) {
                case 1: modulePersons(); break;
                case 2: moduleCourses(); break;
                case 3: moduleLibrary(); break;
                case 4: moduleFinance(); break;
                case 5: moduleHostel();  break;
                case 6: moduleReports(); break;
                case 7: cout << "  Exiting SCMS. Goodbye!" << endl; break;
                default: cout << "  Invalid choice. Try again." << endl;
            }
        } catch (exception& e) {
            cout << "  [EXCEPTION] " << e.what() << endl;
        }
    }

    cleanup();
    return 0;
}
