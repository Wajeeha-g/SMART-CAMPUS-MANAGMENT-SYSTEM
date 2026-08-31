#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

/**
 * @file Exceptions.h
 * @brief All custom exception classes for SCMS
 */

#include <exception>
#include <string>
using namespace std;

// Exception: Course capacity exceeded
class CapacityExceededException : public exception {
private:
    string message;
public:
    CapacityExceededException(const string& courseName) {
        message = "ERROR: Course '" + courseName + "' is full! Enrollment not allowed.";
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Exception: Library item overdue
class OverdueException : public exception {
private:
    string message;
    double fine;
public:
    OverdueException(const string& itemTitle, double fineAmount) {
        fine = fineAmount;
        message = "OVERDUE: '" + itemTitle + "' is overdue! Fine: Rs. " + to_string(fineAmount);
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
    double getFine() const { return fine; }
};

// Exception: Item not found
class ItemNotFoundException : public exception {
private:
    string message;
public:
    ItemNotFoundException(const string& item) {
        message = "NOT FOUND: '" + item + "' does not exist in the system.";
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Exception: Invalid input
class InvalidInputException : public exception {
private:
    string message;
public:
    InvalidInputException(const string& detail) {
        message = "INVALID INPUT: " + detail;
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // EXCEPTIONS_H
