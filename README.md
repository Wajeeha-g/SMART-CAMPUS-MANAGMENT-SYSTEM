# Smart Campus Management System (SCMS)

Smart Campus Management System (SCMS) is a console-based C++ application designed to manage different university campus operations in one integrated system.

The project is developed using Object-Oriented Programming (OOP) concepts and demonstrates how OOP can be used to build a structured and modular management system.

## Features

- Student Management
- Faculty and Staff Management
- Course Management
- Student Enrollment
- Library Management
- Book and Journal Catalog
- Fee and Invoice Management
- Hostel and Room Allocation
- Student Searching and Sorting
- Campus Reports
- File-based Data Persistence
- Exception Handling

## OOP Concepts Demonstrated

This project demonstrates the following OOP concepts:

1. Classes and Objects
2. Encapsulation
3. Constructors
4. Destructors
5. Single Inheritance
6. Multilevel Inheritance
7. Multiple Inheritance
8. Virtual Inheritance
9. Abstract Classes
10. Pure Virtual Functions
11. Runtime Polymorphism
12. Operator Overloading
13. Friend Functions
14. Static Members
15. Copy Constructors
16. Deep Copy
17. Search Functions
18. Array-based Collections
19. Arrays of Objects
20. Exception Handling
21. File I/O
22. Dynamic Memory Management
23. Sorting and Searching
24. Composition
25. Aggregation

## Project Modules

### 1. Person Hierarchy

Manages different types of people in the campus system.

- Person
- Student
- Graduate Student
- Faculty
- Staff

This module demonstrates inheritance, abstract classes, and runtime polymorphism.

### 2. Course & Enrollment

Manages courses, faculty associations, and student enrollment.

This module demonstrates operator overloading, object relationships, and exception handling.

### 3. Library System

Manages library resources such as books and journals.

Features include:

- Add library items
- Search by title
- Borrow/return resources
- Overdue handling
- File-based catalog storage

### 4. Fee & Finance

Manages student fee records and invoices.

This module demonstrates:

- Static members
- Copy constructors
- Deep copying
- Operator overloading
- Dynamic memory management

### 5. Hostel Management

Manages hostel blocks, rooms, and student allocations.

This module demonstrates:

- Multiple inheritance
- Composition
- Virtual inheritance
- Exception handling

### 6. Reports & Utilities

Provides campus-wide reports and utility functions.

Features include:

- Student searching
- GPA-based sorting
- Name-based sorting
- Report generation
- File export

## Technologies Used

- C++
- C++17
- Object-Oriented Programming
- Standard Template Library (STL)
- File Handling
- Exception Handling

## Project Structure

```text
OOP-SCMS/
│
├── src/
│   ├── main.cpp
│   │
│   ├── person/
│   ├── course/
│   ├── library/
│   ├── finance/
│   ├── hostel/
│   └── utils/
│
├── data/
├── run.bat
└── README.md
