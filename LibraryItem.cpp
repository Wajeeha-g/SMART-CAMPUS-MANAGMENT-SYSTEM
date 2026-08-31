/**
 * @file LibraryItem.cpp
 * @brief Implementation of LibraryItem, Book, and Journal
 */

#include "LibraryItem.h"
#include <iostream>
using namespace std;

// ── LibraryItem ───────────────────────────────────────────────
LibraryItem::LibraryItem()
    : itemID("N/A"), title("N/A"), author("N/A"), publicationYear(0) {}

LibraryItem::LibraryItem(string itemID, string title, string author, int pubYear)
    : itemID(itemID), title(title), author(author), publicationYear(pubYear) {}

// ── Book ──────────────────────────────────────────────────────
Book::Book()
    : LibraryItem(), isbn("N/A"), genre("N/A"), copiesAvailable(0) {}

Book::Book(string itemID, string title, string author, int pubYear,
           string isbn, string genre, int copies)
    : LibraryItem(itemID, title, author, pubYear),
      isbn(isbn), genre(genre), copiesAvailable(copies) {}

void Book::checkout() {
    if (copiesAvailable > 0) {
        copiesAvailable--;
        cout << "  Book '" << title << "' checked out. Copies left: " << copiesAvailable << endl;
    } else {
        cout << "  No copies available for '" << title << "'." << endl;
    }
}

void Book::returnBook() {
    copiesAvailable++;
    cout << "  Book '" << title << "' returned. Copies now: " << copiesAvailable << endl;
}

void Book::displayItem() const {
    cout << "  [BOOK] " << title << " by " << author
         << " | ISBN: " << isbn << " | Genre: " << genre
         << " | Copies: " << copiesAvailable << endl;
}

// ── Journal ───────────────────────────────────────────────────
Journal::Journal()
    : LibraryItem(), issn("N/A"), volume(0), issueNumber(0) {}

Journal::Journal(string itemID, string title, string author, int pubYear,
                 string issn, int volume, int issueNumber)
    : LibraryItem(itemID, title, author, pubYear),
      issn(issn), volume(volume), issueNumber(issueNumber) {}

void Journal::checkout() {
    cout << "  Journal '" << title << "' Vol." << volume
         << " Issue " << issueNumber << " checked out." << endl;
}

void Journal::displayItem() const {
    cout << "  [JOURNAL] " << title << " by " << author
         << " | ISSN: " << issn << " | Vol: " << volume
         << " | Issue: " << issueNumber << endl;
}
