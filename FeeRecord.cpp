/**
 * @file FeeRecord.cpp
 * @brief Implementation of FeeRecord and Invoice classes
 *
 * OOP Concepts: Static Members, Copy Constructor, Deep Copy,
 *               Destructor, Operator Overloading (-=), Friend Functions
 */

#include "FeeRecord.h"
#include <iostream>
using namespace std;

// ── Static member definition ──────────────────────────────────
int Invoice::invoiceCounter = 0;

// ── FeeRecord ─────────────────────────────────────────────────

FeeRecord::FeeRecord()
    : studentName("N/A"), rollNo("000"),
      semesterFee(0), hostelFee(0), libraryFine(0),
      totalPaid(0), balance(0) {}

FeeRecord::FeeRecord(string studentName, string rollNo,
                     double semFee, double hostFee, double libFine)
    : studentName(studentName), rollNo(rollNo),
      semesterFee(semFee), hostelFee(hostFee), libraryFine(libFine),
      totalPaid(0) {
    balance = semesterFee + hostelFee + libraryFine;
}

// Copy constructor
FeeRecord::FeeRecord(const FeeRecord& other)
    : studentName(other.studentName), rollNo(other.rollNo),
      semesterFee(other.semesterFee), hostelFee(other.hostelFee),
      libraryFine(other.libraryFine), totalPaid(other.totalPaid),
      balance(other.balance) {
    cout << "  [FeeRecord Copy Constructor called for: " << studentName << "]" << endl;
}

// Copy assignment
FeeRecord& FeeRecord::operator=(const FeeRecord& other) {
    if (this != &other) {
        studentName  = other.studentName;
        rollNo       = other.rollNo;
        semesterFee  = other.semesterFee;
        hostelFee    = other.hostelFee;
        libraryFine  = other.libraryFine;
        totalPaid    = other.totalPaid;
        balance      = other.balance;
    }
    return *this;
}

FeeRecord::~FeeRecord() {
    // No dynamic memory in FeeRecord; nothing to delete
}

// -= operator: record a payment, update balance
FeeRecord& FeeRecord::operator-=(double payment) {
    if (payment <= 0) {
        cout << "  Invalid payment amount!" << endl;
        return *this;
    }
    if (payment > balance) payment = balance;
    totalPaid += payment;
    balance   -= payment;
    cout << "  Payment of Rs. " << payment << " recorded."
         << " Remaining balance: Rs. " << balance << endl;
    return *this;
}

void FeeRecord::displayFeeRecord() const {
    cout << "  ========== FEE RECORD ==========" << endl;
    cout << "  Student     : " << studentName  << endl;
    cout << "  Roll No     : " << rollNo       << endl;
    cout << "  Semester Fee: Rs. " << semesterFee << endl;
    cout << "  Hostel Fee  : Rs. " << hostelFee   << endl;
    cout << "  Library Fine: Rs. " << libraryFine  << endl;
    cout << "  Total Paid  : Rs. " << totalPaid    << endl;
    cout << "  Balance     : Rs. " << balance      << endl;
    cout << "  =================================" << endl;
}

// ── Invoice ───────────────────────────────────────────────────

Invoice::Invoice()
    : invoiceID(++invoiceCounter), date("N/A"),
      items(new string[10]), itemCount(0), totalAmount(0) {}

Invoice::Invoice(string date, double totalAmount)
    : invoiceID(++invoiceCounter), date(date),
      items(new string[10]), itemCount(0), totalAmount(totalAmount) {}

// Copy constructor (deep copy)
Invoice::Invoice(const Invoice& other)
    : invoiceID(++invoiceCounter), date(other.date),
      items(new string[10]), itemCount(other.itemCount),
      totalAmount(other.totalAmount) {
    for (int i = 0; i < itemCount; i++)
        items[i] = other.items[i];
    cout << "  [Invoice Copy Constructor called, new ID: " << invoiceID << "]" << endl;
}

// Copy assignment
Invoice& Invoice::operator=(const Invoice& other) {
    if (this != &other) {
        delete[] items;
        items       = new string[10];
        date        = other.date;
        itemCount   = other.itemCount;
        totalAmount = other.totalAmount;
        for (int i = 0; i < itemCount; i++)
            items[i] = other.items[i];
    }
    return *this;
}

// Destructor — free dynamic array
Invoice::~Invoice() {
    delete[] items;
    items = nullptr;
}

void Invoice::addItem(const string& item) {
    if (itemCount < 10)
        items[itemCount++] = item;
}

void Invoice::displayInvoice() const {
    cout << *this;
}

// Friend: operator<<
ostream& operator<<(ostream& os, const Invoice& inv) {
    os << "  ========== INVOICE #" << inv.invoiceID << " ==========" << endl;
    os << "  Date         : " << inv.date         << endl;
    os << "  Items        :" << endl;
    for (int i = 0; i < inv.itemCount; i++)
        os << "    - " << inv.items[i] << endl;
    os << "  Total Amount : Rs. " << inv.totalAmount << endl;
    os << "  ========================================" << endl;
    return os;
}
