#ifndef FEERECORD_H
#define FEERECORD_H

/**
 * @file FeeRecord.h
 * @brief FeeRecord and Invoice classes
 *
 * OOP Concepts: Static Members, Copy Constructor, Deep Copy,
 *               Destructor, Operator Overloading (-=)
 */

#include <string>
#include <iostream>
using namespace std;

// ── FeeRecord ─────────────────────────────────────────────────
class FeeRecord {
private:
    string studentName;
    string rollNo;
    double semesterFee;
    double hostelFee;
    double libraryFine;
    double totalPaid;
    double balance;

public:
    FeeRecord();
    FeeRecord(string studentName, string rollNo,
              double semFee, double hostFee, double libFine);

    // Copy constructor (deep copy)
    FeeRecord(const FeeRecord& other);

    // Copy assignment operator
    FeeRecord& operator=(const FeeRecord& other);

    // Destructor
    ~FeeRecord();

    // -= operator: record a payment
    FeeRecord& operator-=(double payment);

    void displayFeeRecord() const;

    // Getters
    string getStudentName() const { return studentName; }
    string getRollNo()      const { return rollNo; }
    double getBalance()     const { return balance; }
    double getTotalPaid()   const { return totalPaid; }
};

// ── Invoice ───────────────────────────────────────────────────
class Invoice {
private:
    int    invoiceID;
    string date;
    string* items;       // Dynamically allocated array
    int    itemCount;
    double totalAmount;

    static int invoiceCounter;  // Shared across all Invoice objects

public:
    Invoice();
    Invoice(string date, double totalAmount);

    // Copy constructor
    Invoice(const Invoice& other);

    // Copy assignment
    Invoice& operator=(const Invoice& other);

    // Destructor — cleans up dynamic array
    ~Invoice();

    void addItem(const string& item);
    void displayInvoice() const;

    // Friend: stream insertion
    friend ostream& operator<<(ostream& os, const Invoice& inv);

    static int getInvoiceCounter() { return invoiceCounter; }

    int    getInvoiceID()    const { return invoiceID; }
    double getTotalAmount()  const { return totalAmount; }
};

#endif // FEERECORD_H
