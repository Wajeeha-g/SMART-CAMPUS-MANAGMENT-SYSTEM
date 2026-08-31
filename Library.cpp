/**
 * @file Library.cpp
 * @brief Implementation of Library class
 *
 * OOP Concepts: File I/O (fstream), Exception Handling,
 *               Arrays of Objects, Search Functions, Destructor
 */

#include "Library.h"
#include "../utils/Exceptions.h"
#include <iostream>
#include <fstream>
using namespace std;

const string Library::CATALOG_FILE = "data/library_catalog.txt";

Library::Library() : itemCount(0), issuedCount(0) {
    for (int i = 0; i < 100; i++) catalog[i] = nullptr;
}

// Destructor: clean up dynamically allocated items
Library::~Library() {
    for (int i = 0; i < itemCount; i++) {
        delete catalog[i];
        catalog[i] = nullptr;
    }
}

void Library::addItem(LibraryItem* item) {
    if (itemCount < 100)
        catalog[itemCount++] = item;
    else
        cout << "  Library catalog is full!" << endl;
}

void Library::removeItem(const string& itemID) {
    for (int i = 0; i < itemCount; i++) {
        if (catalog[i] && catalog[i]->getItemID() == itemID) {
            delete catalog[i];
            // Shift left
            for (int j = i; j < itemCount - 1; j++)
                catalog[j] = catalog[j + 1];
            catalog[--itemCount] = nullptr;
            cout << "  Item removed: " << itemID << endl;
            return;
        }
    }
    throw ItemNotFoundException(itemID);
}

LibraryItem* Library::searchByTitle(const string& title) const {
    for (int i = 0; i < itemCount; i++)
        if (catalog[i] && catalog[i]->getTitle() == title)
            return catalog[i];
    return nullptr;
}

LibraryItem* Library::searchByID(const string& itemID) const {
    for (int i = 0; i < itemCount; i++)
        if (catalog[i] && catalog[i]->getItemID() == itemID)
            return catalog[i];
    return nullptr;
}

void Library::issueItem(const string& rollNo, const string& itemID, const string& date) {
    LibraryItem* item = searchByID(itemID);
    if (!item) throw ItemNotFoundException(itemID);

    item->checkout();
    if (issuedCount < 50) {
        issuedRecords[issuedCount++] = {rollNo, itemID, date, false};
        cout << "  Issued to Roll No: " << rollNo << " on " << date << endl;
    }
}

void Library::returnItem(const string& rollNo, const string& itemID) {
    for (int i = 0; i < issuedCount; i++) {
        if (issuedRecords[i].rollNo == rollNo && issuedRecords[i].itemID == itemID) {
            if (issuedRecords[i].isOverdue)
                throw OverdueException(itemID, 50.0);

            // Return the book
            LibraryItem* item = searchByID(itemID);
            if (item) {
                Book* b = dynamic_cast<Book*>(item);
                if (b) b->returnBook();
            }
            // Remove issued record
            for (int j = i; j < issuedCount - 1; j++)
                issuedRecords[j] = issuedRecords[j + 1];
            issuedCount--;
            return;
        }
    }
    cout << "  No issued record found for Roll: " << rollNo << ", Item: " << itemID << endl;
}

// ── File I/O ──────────────────────────────────────────────────

void Library::saveCatalog() const {
    ofstream file(CATALOG_FILE);
    if (!file.is_open()) {
        cout << "  ERROR: Cannot open file for writing." << endl;
        return;
    }
    for (int i = 0; i < itemCount; i++) {
        if (!catalog[i]) continue;
        file << catalog[i]->getType()   << "|"
             << catalog[i]->getItemID() << "|"
             << catalog[i]->getTitle()  << "|"
             << catalog[i]->getAuthor() << "|"
             << catalog[i]->getPubYear();

        Book* b = dynamic_cast<Book*>(catalog[i]);
        if (b)
            file << "|" << b->getISBN() << "|" << b->getGenre() << "|" << b->getCopies();

        Journal* j = dynamic_cast<Journal*>(catalog[i]);
        if (j)
            file << "|" << j->getISSN() << "|" << j->getVolume() << "|" << j->getIssueNumber();

        file << "\n";
    }
    file.close();
    cout << "  Catalog saved to " << CATALOG_FILE << endl;
}

void Library::loadCatalog() {
    ifstream file(CATALOG_FILE);
    if (!file.is_open()) {
        cout << "  No existing catalog file found. Starting fresh." << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        // Simple tokenizer
        string tokens[10];
        int t = 0;
        string cur;
        for (char ch : line) {
            if (ch == '|') { tokens[t++] = cur; cur = ""; }
            else           { cur += ch; }
        }
        tokens[t++] = cur;

        if (t < 5) continue;
        string type   = tokens[0];
        string id     = tokens[1];
        string title  = tokens[2];
        string author = tokens[3];
        int    year   = stoi(tokens[4]);

        if (type == "Book" && t >= 8) {
            addItem(new Book(id, title, author, year,
                             tokens[5], tokens[6], stoi(tokens[7])));
        } else if (type == "Journal" && t >= 8) {
            addItem(new Journal(id, title, author, year,
                                tokens[5], stoi(tokens[6]), stoi(tokens[7])));
        }
    }
    file.close();
    cout << "  Catalog loaded: " << itemCount << " items." << endl;
}

void Library::displayCatalog() const {
    cout << "\n  ===== LIBRARY CATALOG (" << itemCount << " items) =====" << endl;
    for (int i = 0; i < itemCount; i++)
        if (catalog[i]) catalog[i]->displayItem();
}

void Library::displayIssuedItems() const {
    cout << "\n  ===== ISSUED ITEMS (" << issuedCount << ") =====" << endl;
    for (int i = 0; i < issuedCount; i++)
        cout << "  Roll: " << issuedRecords[i].rollNo
             << " | Item: " << issuedRecords[i].itemID
             << " | Date: " << issuedRecords[i].issueDate << endl;
}
