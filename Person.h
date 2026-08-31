#ifndef PERSON_H
#define PERSON_H

/**
 * @file Person.h
 * @brief Abstract base class for all persons in SCMS
 *
 * OOP Concepts: Abstract Class, Pure Virtual Functions, Encapsulation
 */

#include <string>
#include <iostream>
using namespace std;

class Person {
protected:
    string name;
    string cnic;
    int age;
    string contact;

public:
    // Parameterized constructor
    Person(string name, string cnic, int age, string contact);

    // Virtual destructor
    virtual ~Person() = default;

    // Pure virtual function — makes Person abstract
    virtual void displayInfo() const = 0;

    // Getters
    string getName()    const { return name; }
    string getCNIC()    const { return cnic; }
    int    getAge()     const { return age; }
    string getContact() const { return contact; }

    // Setters
    void setName(const string& n)    { name = n; }
    void setCNIC(const string& c)    { cnic = c; }
    void setAge(int a)               { age = a; }
    void setContact(const string& c) { contact = c; }
};

#endif // PERSON_H
