/**
 * @file HostelManager.cpp
 * @brief Implementation of Room, HostelBlock, and HostelManager
 *
 * OOP Concepts: Multiple Inheritance, Virtual Inheritance,
 *               Composition, Arrays of Objects
 */

#include "HostelManager.h"
#include <iostream>
using namespace std;

// ── Room ──────────────────────────────────────────────────────

Room::Room() : roomNumber(0), type("single"), floor(1), occupantCount(0), maxOccupants(1) {
    for (int i = 0; i < 3; i++) occupants[i] = nullptr;
}

Room::Room(int roomNumber, string type, int floor)
    : roomNumber(roomNumber), type(type), floor(floor), occupantCount(0) {
    for (int i = 0; i < 3; i++) occupants[i] = nullptr;
    if      (type == "single") maxOccupants = 1;
    else if (type == "double") maxOccupants = 2;
    else                       maxOccupants = 3;
}

bool Room::addOccupant(Student* s) {
    if (isFull()) return false;
    occupants[occupantCount++] = s;
    return true;
}

bool Room::removeOccupant(const string& rollNo) {
    for (int i = 0; i < occupantCount; i++) {
        if (occupants[i] && occupants[i]->getRollNo() == rollNo) {
            for (int j = i; j < occupantCount - 1; j++)
                occupants[j] = occupants[j + 1];
            occupants[--occupantCount] = nullptr;
            return true;
        }
    }
    return false;
}

void Room::displayRoom() const {
    cout << "    Room " << roomNumber << " [" << type << "] Floor " << floor
         << " | Occupants: " << occupantCount << "/" << maxOccupants << endl;
    for (int i = 0; i < occupantCount; i++)
        if (occupants[i])
            cout << "      -> " << occupants[i]->getName()
                 << " (" << occupants[i]->getRollNo() << ")" << endl;
}

// ── HostelBlock ───────────────────────────────────────────────

HostelBlock::HostelBlock() : blockName("Block-A"), roomCount(0) {}

HostelBlock::HostelBlock(string blockName, int numRooms)
    : blockName(blockName), roomCount(0) {
    int count = (numRooms > 20) ? 20 : numRooms;
    for (int i = 0; i < count; i++) {
        string type = (i % 3 == 0) ? "single" : (i % 3 == 1) ? "double" : "triple";
        rooms[roomCount++] = Room(101 + i, type, (i / 5) + 1);
    }
}

Room* HostelBlock::findAvailableRoom() {
    for (int i = 0; i < roomCount; i++)
        if (!rooms[i].isFull()) return &rooms[i];
    return nullptr;
}

void HostelBlock::displayBlock() const {
    cout << "  == Block: " << blockName << " (" << roomCount << " rooms) ==" << endl;
    for (int i = 0; i < roomCount; i++)
        rooms[i].displayRoom();
}

// ── HostelManager ─────────────────────────────────────────────

HostelManager::HostelManager() : blockCount(0) {}

void HostelManager::addBlock(const HostelBlock& block) {
    if (blockCount < 5)
        blocks[blockCount++] = block;
}

void HostelManager::allocateRoom(Student* s, int /*roomNum*/) {
    for (int b = 0; b < blockCount; b++) {
        Room* r = blocks[b].findAvailableRoom();
        if (r) {
            r->addOccupant(s);
            cout << "  Room allocated to " << s->getName()
                 << " in " << blocks[b].getBlockName() << endl;
            return;
        }
    }
    cout << "  No available rooms for " << s->getName() << endl;
}

void HostelManager::vacateRoom(Student* s) {
    for (int b = 0; b < blockCount; b++) {
        for (int r = 0; r < blocks[b].getRoomCount(); r++) {
            Room* room = blocks[b].getRoom(r);
            if (room->removeOccupant(s->getRollNo())) {
                cout << "  " << s->getName() << " has vacated their room." << endl;
                return;
            }
        }
    }
    cout << "  Student not found in any hostel room." << endl;
}

void HostelManager::generateReport() const {
    cout << "\n  ========== HOSTEL OCCUPANCY REPORT ==========" << endl;
    for (int b = 0; b < blockCount; b++)
        blocks[b].displayBlock();
    cout << "  =============================================" << endl;
}

void HostelManager::displayAllBlocks() const {
    generateReport();
}
