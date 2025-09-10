#include <iostream>
#include <limits>
#include <string>
#include "Guest.h"
#include "HotelRoom.h"
#include "CheckIn.h"
#include "Validation.h" 

GuestHashTable guestTable(101);
AVLTree roomTree;
CheckInList checkInRecords;

void displayMenu() {
    std::cout << "\n===== Hotel Registration System Menu =====\n";
    std::cout << "--- Guest Management ---\n";
    std::cout << "1. Register New Guest\n";
    std::cout << "2. Delete Guest Data\n";
    std::cout << "3. Find Guest by Passport\n";
    std::cout << "4. Find Guest by Name\n";
    std::cout << "5. View All Guests\n";
    std::cout << "6. Clear All Guest Data\n";
    std::cout << "--- Room Management ---\n";
    std::cout << "7. Add New Hotel Room\n";
    std::cout << "8. Delete Hotel Room Data\n";
    std::cout << "9. Find Room by Number\n";
    std::cout << "10. Find Rooms by Equipment\n";
    std::cout << "11. View All Rooms\n";
    std::cout << "12. Clear All Room Data\n";
    std::cout << "--- Check-In/Out ---\n";
    std::cout << "13. Register Guest Check-In\n";
    std::cout << "14. Register Guest Check-Out\n";
    std::cout << "15. View All Check-In Records\n";
    std::cout << "0. Exit\n";
    std::cout << "=======================================\n";
    std::cout << "Enter your choice: ";
}

void registerNewGuest() {
    Guest newGuest;
    
    while (true) {
        newGuest.passportNumber = getValidatedString("Enter Passport Number (NNNN-NNNNNN): ", isValidPassportFormat);
        if (guestTable.findGuestByPassport(newGuest.passportNumber) == nullptr) {
            break; // Passport is unique, exit loop
        }
        std::cout << "Error: A guest with this passport number already exists. Please enter a different one." << std::endl;
    }

    newGuest.fullName = getNonEmptyString("Enter Full Name: ");
    newGuest.birthYear = getIntegerInRange("Enter Year of Birth: ", 1900, 2024);
    newGuest.address = getNonEmptyString("Enter Address: ");
    newGuest.purposeOfStay = getNonEmptyString("Enter Purpose of Stay: ");
    guestTable.addGuest(newGuest);
}

void deleteGuest() {
    std::string passport = getValidatedString("Enter passport number of guest to delete (NNNN-NNNNNN): ", isValidPassportFormat);

    if (checkInRecords.isGuestCheckedIn(passport)) {
        std::cout << "Error: Cannot delete guest. They are currently checked into a room." << std::endl;
        return;
    }
    if (guestTable.removeGuest(passport)) {
        std::cout << "Guest data deleted successfully." << std::endl;
    } else {
        std::cout << "Error: Guest with that passport number not found." << std::endl;
    }
}

void findGuestByPassport() {
    std::string passport = getValidatedString("Enter passport number to search for (NNNN-NNNNNN): ", isValidPassportFormat);
    Guest* guest = guestTable.findGuestByPassport(passport);
    if (guest) {
        std::cout << "\n--- Guest Found ---" << std::endl;
        std::cout << "Passport: " << guest->passportNumber << std::endl;
        std::cout << "Full Name: " << guest->fullName << std::endl;
        std::cout << "Birth Year: " << guest->birthYear << std::endl;
        std::cout << "Address: " << guest->address << std::endl;
        std::cout << "Purpose: " << guest->purposeOfStay << std::endl;

        CheckInRecord* record = checkInRecords.findRecordByPassport(passport);
        if (record) {
            std::cout << "Currently staying in Room: " << record->roomNumber << std::endl;
        } else {
            std::cout << "Not currently checked into any room." << std::endl;
        }
        std::cout << "--------------------" << std::endl;

    } else {
        std::cout << "Guest not found." << std::endl;
    }
}

void findGuestByName() {
    std::string name = getNonEmptyString("Enter a name or part of a name to search for: ");
    std::vector<Guest> guests = guestTable.findGuestsByName(name);
    if (!guests.empty()) {
        std::cout << "\n--- Found Guests ---" << std::endl;
        for (const auto& guest : guests) {
            std::cout << "Name: " << guest.fullName << ", Passport: " << guest.passportNumber << std::endl;
        }
        std::cout << "--------------------" << std::endl;
    } else {
        std::cout << "No guests found matching that name." << std::endl;
    }
}

void addHotelRoom() {
    HotelRoom newRoom;
    newRoom.roomNumber = getValidatedString("Enter Room Number (e.g., L101, O203): ", isValidRoomNumberFormat);
    newRoom.capacity = getIntegerInRange("Enter Capacity (number of beds): ", 1, 10);
    newRoom.numberOfRooms = getIntegerInRange("Enter Number of Rooms: ", 1, 5);
    newRoom.hasBathroom = (getIntegerInRange("Has private bathroom? (1 for yes, 0 for no): ", 0, 1) == 1);
    newRoom.equipment = getNonEmptyString("Enter Equipment (comma-separated, e.g., TV,refrigerator,AC): ");
    
    roomTree.addRoom(newRoom);
    std::cout << "Room added successfully." << std::endl;
}

void deleteHotelRoom() {
    std::string roomNum = getValidatedString("Enter room number to delete (e.g., L101): ", isValidRoomNumberFormat);

    if (checkInRecords.countGuestsInRoom(roomNum) > 0) {
        std::cout << "Error: Cannot delete room. It is currently occupied." << std::endl;
        return;
    }
    if (roomTree.removeRoom(roomNum)) {
        std::cout << "Room data deleted successfully." << std::endl;
    } else {
        std::cout << "Error: Room with that number not found." << std::endl;
    }
}

void findRoomByNumber() {
    std::string roomNum = getValidatedString("Enter room number to search for (e.g., L101): ", isValidRoomNumberFormat);
    HotelRoom* room = roomTree.findRoom(roomNum);
    if (room) {
        std::cout << "\n--- Room Found ---" << std::endl;
        std::cout << "Room Number: " << room->roomNumber << std::endl;
        std::cout << "Capacity: " << room->capacity << std::endl;
        std::cout << "Number of rooms: " << room->numberOfRooms << std::endl;
        std::cout << "Bathroom: " << (room->hasBathroom ? "Yes" : "No") << std::endl;
        std::cout << "Equipment: " << room->equipment << std::endl;

        std::vector<CheckInRecord> occupants = checkInRecords.findRecordsByRoom(roomNum);
        if (!occupants.empty()) {
            std::cout << "Occupants:" << std::endl;
            for (const auto& rec : occupants) {
                 Guest* guest = guestTable.findGuestByPassport(rec.passportNumber);
                 if(guest) {
                     std::cout << "  - Name: " << guest->fullName << ", Passport: " << rec.passportNumber << std::endl;
                 }
            }
        } else {
            std::cout << "This room is currently empty." << std::endl;
        }
        std::cout << "--------------------" << std::endl;
    } else {
        std::cout << "Room not found." << std::endl;
    }
}

void findRoomsByEquipment() {
    std::string query = getNonEmptyString("Enter equipment to search for (e.g., TV): ");
    std::vector<HotelRoom> rooms = roomTree.findRoomsByEquipment(query);
    if (!rooms.empty()) {
        std::cout << "\n--- Rooms Found with '" << query << "' ---" << std::endl;
        for (const auto& room : rooms) {
            std::cout << "Room: " << room.roomNumber
                      << ", Capacity: " << room.capacity
                      << ", Rooms: " << room.numberOfRooms
                      << ", Equipment: " << room.equipment << std::endl;
        }
        std::cout << "-----------------------------------" << std::endl;
    } else {
        std::cout << "No rooms found with that equipment." << std::endl;
    }
}


void registerCheckIn() {
    CheckInRecord newRecord;
    newRecord.passportNumber = getValidatedString("Enter Guest's Passport Number (NNNN-NNNNNN): ", isValidPassportFormat);

    if (guestTable.findGuestByPassport(newRecord.passportNumber) == nullptr) {
        std::cout << "Error: Guest with this passport number is not registered." << std::endl;
        return;
    }
    
    // NEW: Check if the guest is already checked in somewhere else
    if (checkInRecords.isGuestCheckedIn(newRecord.passportNumber)) {
        std::cout << "Error: This guest is already checked into another room." << std::endl;
        return;
    }

    newRecord.roomNumber = getValidatedString("Enter Room Number (e.g., L101): ", isValidRoomNumberFormat);

    HotelRoom* room = roomTree.findRoom(newRecord.roomNumber);
    if (room == nullptr) {
        std::cout << "Error: This room number does not exist." << std::endl;
        return;
    }

    int currentOccupants = checkInRecords.countGuestsInRoom(newRecord.roomNumber);
    if (currentOccupants >= room->capacity) {
        std::cout << "Error: This room is full. No available space." << std::endl;
        return;
    }

    newRecord.checkInDate = getValidatedString("Enter Check-In Date (YYYY-MM-DD): ", isValidDateFormat);
    newRecord.checkOutDate = ""; // Ensure checkout date is empty on new check-in

    checkInRecords.addRecord(newRecord);
    std::cout << "Guest checked in successfully." << std::endl;
}

void registerCheckOut() {
    std::string passport = getValidatedString("Enter Guest's Passport Number to check out (NNNN-NNNNNN): ", isValidPassportFormat);
    std::string roomNum = getValidatedString("Enter Room Number they are checking out from (e.g., L101): ", isValidRoomNumberFormat);
    
    // MODIFIED: Ask for checkout date and call the updated method
    std::string checkOutDate = getValidatedString("Enter Check-Out Date (YYYY-MM-DD): ", isValidDateFormat);

    if (checkInRecords.registerCheckOut(passport, roomNum, checkOutDate)) {
        std::cout << "Guest checked out successfully." << std::endl;
    } else {
        std::cout << "Error: No active check-in record found for this guest in this room." << std::endl;
    }
}

int main() {
    int choice;
    do {
        displayMenu();
        choice = getIntegerInRange("", 0, 15);

        switch (choice) {
            case 1: registerNewGuest(); break;
            case 2: deleteGuest(); break;
            case 3: findGuestByPassport(); break;
            case 4: findGuestByName(); break;
            case 5: guestTable.displayAllGuests(); break;
            case 6: guestTable.clearAll(); break;
            case 7: addHotelRoom(); break;
            case 8: deleteHotelRoom(); break;
            case 9: findRoomByNumber(); break;
            case 10: findRoomsByEquipment(); break;
            case 11: roomTree.displayAllRooms(); break;
            case 12: roomTree.clearAll(); break;
            case 13: registerCheckIn(); break;
            case 14: registerCheckOut(); break;
            case 15: checkInRecords.displayAllRecords(); break;
            case 0: std::cout << "Exiting the system. Goodbye!\n"; break;
            default: std::cout << "Invalid choice. Please try again.\n"; break;
        }
    } while (choice != 0);

    return 0;
}