// Guest.h
#ifndef GUEST_H
#define GUEST_H

#include <string>
#include <vector>

// Structure to hold guest information
struct Guest {
    std::string passportNumber;
    std::string fullName;
    int birthYear;
    std::string address;
    std::string purposeOfStay;
    bool isOccupied; // To mark if the slot in the hash table is used

    Guest() : birthYear(0), isOccupied(false) {}
};

// Class for the hash table to store guests
class GuestHashTable {
private:
    std::vector<Guest> table;
    int capacity;
    int currentSize;

    // Hash function for passport number
    int hashFunction(const std::string& key);
    // Function for quadratic probing
    int quadraticProbe(int index, int i);

public:
    GuestHashTable(int size = 101); // Prime number for better distribution
    void addGuest(const Guest& guest);
    bool removeGuest(const std::string& passportNumber);
    Guest* findGuestByPassport(const std::string& passportNumber);
    std::vector<Guest> findGuestsByName(const std::string& fullName);
    void displayAllGuests();
    void clearAll();
    int getSize() const;
};

#endif // GUEST_H