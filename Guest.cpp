#include "Guest.h"
#include <iostream>
#include <functional>

GuestHashTable::GuestHashTable(int size) : capacity(size), currentSize(0) {
    table.resize(capacity);
}

// Simple hash function based on the sum of characters
int GuestHashTable::hashFunction(const std::string& key) {
    unsigned long hash = 0;
    for (char c : key) {
        if (isdigit(c)) {
            hash = 31 * hash + (c - '0');
        }
    }
    return hash % capacity;
}

int GuestHashTable::quadraticProbe(int index, int i) {
    return (index + i * i) % capacity;
}

void GuestHashTable::addGuest(const Guest& guest) {
    if (currentSize == capacity) {
        std::cout << "Error: Hash table is full." << std::endl;
        return;
    }

    int index = hashFunction(guest.passportNumber);
    int i = 0;
    while (table[index].isOccupied) {
        if (table[index].passportNumber == guest.passportNumber) {
            std::cout << "Error: Guest with this passport number already exists." << std::endl;
            return;
        }
        i++;
        index = quadraticProbe(hashFunction(guest.passportNumber), i);
    }
    table[index] = guest;
    table[index].isOccupied = true;
    currentSize++;
    std::cout << "Guest successfully registered." << std::endl;
}

bool GuestHashTable::removeGuest(const std::string& passportNumber) {
    int index = hashFunction(passportNumber);
    int i = 0;
    while (table[index].isOccupied) {
        if (table[index].passportNumber == passportNumber) {
            table[index].isOccupied = false;
            table[index] = Guest(); // Clear the data
            currentSize--;
            return true;
        }
        i++;
        index = quadraticProbe(hashFunction(passportNumber), i);
        if (i >= capacity) break; // Avoid infinite loop
    }
    return false;
}

Guest* GuestHashTable::findGuestByPassport(const std::string& passportNumber) {
    int index = hashFunction(passportNumber);
    int i = 0;
    while (table[index].isOccupied) {
        if (table[index].passportNumber == passportNumber) {
            return &table[index];
        }
        i++;
        index = quadraticProbe(hashFunction(passportNumber), i);
        if (i >= capacity) break;
    }
    return nullptr;
}

// Simple linear search for finding by name
std::vector<Guest> GuestHashTable::findGuestsByName(const std::string& nameFragment) {
    std::vector<Guest> foundGuests;
    for (int i = 0; i < capacity; ++i) {
        if (table[i].isOccupied && table[i].fullName.find(nameFragment) != std::string::npos) {
            foundGuests.push_back(table[i]);
        }
    }
    return foundGuests;
}

void GuestHashTable::displayAllGuests() {
    std::cout << "\n--- All Registered Guests ---" << std::endl;
    bool found = false;
    for (int i = 0; i < capacity; ++i) {
        if (table[i].isOccupied) {
            std::cout << "Passport: " << table[i].passportNumber
                      << ", Name: " << table[i].fullName << std::endl;
            found = true;
        }
    }
    if (!found) {
        std::cout << "No guests are registered." << std::endl;
    }
    std::cout << "---------------------------" << std::endl;
}

void GuestHashTable::clearAll() {
    table.assign(capacity, Guest());
    currentSize = 0;
    std::cout << "All guest data has been cleared." << std::endl;
}

int GuestHashTable::getSize() const {
    return currentSize;
}