#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

/**
 * @file LibraryItem.h
 * @brief Abstract base class for library items; Book and Journal derived classes
 *
 * OOP Concepts: Abstract Class, Pure Virtual, Inheritance, File I/O
 */

#include <string>
#include <iostream>
using namespace std;

// ── Abstract Base ─────────────────────────────────────────────
class LibraryItem {
protected:
    string itemID;
    string title;
    string author;
    int    publicationYear;

public:
    LibraryItem();
    LibraryItem(string itemID, string title, string author, int pubYear);
    virtual ~LibraryItem() = default;

    // Pure virtual — makes LibraryItem abstract
    virtual void checkout() = 0;
    virtual void displayItem() const = 0;
    virtual string getType() const = 0;

    // Getters
    string getItemID()  const { return itemID; }
    string getTitle()   const { return title; }
    string getAuthor()  const { return author; }
    int    getPubYear() const { return publicationYear; }
};

// ── Book ──────────────────────────────────────────────────────
class Book : public LibraryItem {
private:
    string isbn;
    string genre;
    int    copiesAvailable;

public:
    Book();
    Book(string itemID, string title, string author, int pubYear,
         string isbn, string genre, int copies);

    void checkout() override;
    void returnBook();
    void displayItem() const override;
    string getType() const override { return "Book"; }

    string getISBN()   const { return isbn; }
    string getGenre()  const { return genre; }
    int    getCopies() const { return copiesAvailable; }
    void   setCopies(int c)  { copiesAvailable = c; }
};

// ── Journal ───────────────────────────────────────────────────
class Journal : public LibraryItem {
private:
    string issn;
    int    volume;
    int    issueNumber;

public:
    Journal();
    Journal(string itemID, string title, string author, int pubYear,
            string issn, int volume, int issueNumber);

    void checkout() override;
    void displayItem() const override;
    string getType() const override { return "Journal"; }

    string getISSN()        const { return issn; }
    int    getVolume()      const { return volume; }
    int    getIssueNumber() const { return issueNumber; }
};

#endif // LIBRARYITEM_H
