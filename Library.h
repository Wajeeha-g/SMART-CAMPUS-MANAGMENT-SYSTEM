#ifndef LIBRARY_H
#define LIBRARY_H

/**
 * @file Library.h
 * @brief Library class managing catalog with File I/O and search
 *
 * OOP Concepts: Arrays of Pointers, File I/O (fstream),
 *               Exception Handling, Search Functions
 */

#include "LibraryItem.h"
#include <fstream>
using namespace std;

// Simple struct to track issued items
struct IssuedRecord {
    string rollNo;
    string itemID;
    string issueDate;
    bool   isOverdue;
};

class Library {
private:
    LibraryItem* catalog[100];   // Array of pointers (polymorphism)
    int          itemCount;
    IssuedRecord issuedRecords[50];
    int          issuedCount;

    static const string CATALOG_FILE;

public:
    Library();
    ~Library();

    void addItem(LibraryItem* item);
    void removeItem(const string& itemID);

    // Search
    LibraryItem* searchByTitle(const string& title) const;
    LibraryItem* searchByID(const string& itemID) const;

    // Issue / Return
    void issueItem(const string& rollNo, const string& itemID, const string& date);
    void returnItem(const string& rollNo, const string& itemID);

    // File I/O — persistence
    void saveCatalog() const;
    void loadCatalog();

    void displayCatalog()     const;
    void displayIssuedItems() const;
    int  getItemCount()       const { return itemCount; }
};

#endif // LIBRARY_H
