#ifndef HOSTELMANAGER_H
#define HOSTELMANAGER_H

/**
 * @file HostelManager.h
 * @brief Hostel module: Room, HostelBlock, HostelManager
 *
 * OOP Concepts: Multiple Inheritance, Virtual Inheritance (Diamond Problem),
 *               Composition, Abstract Classes as Interfaces, Arrays of Objects
 */

#include "../person/Student.h"
#include <string>
#include <iostream>
using namespace std;

// ── Interface 1: Accommodation ────────────────────────────────
class Accommodation {
public:
    virtual ~Accommodation() = default;
    virtual void allocateRoom(Student* s, int roomNum) = 0;
    virtual void vacateRoom(Student* s) = 0;
};

// ── Interface 2: Reportable ───────────────────────────────────
class Reportable {
public:
    virtual ~Reportable() = default;
    virtual void generateReport() const = 0;
};

// ── Room ──────────────────────────────────────────────────────
class Room {
private:
    int     roomNumber;
    string  type;          // single / double / triple
    int     floor;
    Student* occupants[3];
    int     occupantCount;
    int     maxOccupants;

public:
    Room();
    Room(int roomNumber, string type, int floor);

    bool addOccupant(Student* s);
    bool removeOccupant(const string& rollNo);
    bool isFull()  const { return occupantCount >= maxOccupants; }
    bool isEmpty() const { return occupantCount == 0; }

    int    getRoomNumber()    const { return roomNumber; }
    string getType()          const { return type; }
    int    getFloor()         const { return floor; }
    int    getOccupantCount() const { return occupantCount; }
    int    getMaxOccupants()  const { return maxOccupants; }

    void displayRoom() const;
};

// ── HostelBlock ───────────────────────────────────────────────
class HostelBlock {
private:
    string blockName;
    Room   rooms[20];    // Composition: array of Room objects
    int    roomCount;

public:
    HostelBlock();
    HostelBlock(string blockName, int numRooms);

    Room*  findAvailableRoom();
    Room*  getRoom(int index) { return &rooms[index]; }
    int    getRoomCount()     const { return roomCount; }
    string getBlockName()     const { return blockName; }

    void displayBlock() const;
};

// ── HostelManager (Multiple Inheritance + Virtual Inheritance) ─
class HostelManager : public virtual Accommodation,
                      public virtual Reportable {
private:
    HostelBlock blocks[5];   // Composition: HostelBlock inside HostelManager
    int         blockCount;

public:
    HostelManager();

    void addBlock(const HostelBlock& block);

    // Implement pure virtuals from both interfaces
    void allocateRoom(Student* s, int roomNum) override;
    void vacateRoom(Student* s) override;
    void generateReport() const override;

    void displayAllBlocks() const;
    int  getBlockCount() const { return blockCount; }
};

#endif // HOSTELMANAGER_H
