#include "CheckIn.h"
#include <iostream>

CheckInList::CheckInList() : head(nullptr) {}

CheckInList::~CheckInList() {
    clearAll();
}

ListNode* CheckInList::sortedInsert(ListNode* sortedHead, ListNode* newNode) {
    if (sortedHead == nullptr || sortedHead->data.roomNumber >= newNode->data.roomNumber) {
        newNode->next = sortedHead;
        return newNode;
    } else {
        ListNode* current = sortedHead;
        while (current->next != nullptr && current->next->data.roomNumber < newNode->data.roomNumber) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    return sortedHead;
}

void CheckInList::addRecord(const CheckInRecord& record) {
    ListNode* newNode = new ListNode{record, nullptr};
    head = sortedInsert(head, newNode);
}

// MODIFIED: Renamed and changed logic. Now updates a record instead of deleting it.
bool CheckInList::registerCheckOut(const std::string& passportNumber, const std::string& roomNumber, const std::string& checkOutDate) {
    ListNode* current = head;
    while (current != nullptr) {
        // Find an active check-in for this guest and room
        if (current->data.passportNumber == passportNumber &&
            current->data.roomNumber == roomNumber &&
            current->data.checkOutDate.empty()) {
            current->data.checkOutDate = checkOutDate;
            return true;
        }
        current = current->next;
    }
    return false; // No active record found to update
}

// MODIFIED: Now only finds active check-ins
CheckInRecord* CheckInList::findRecordByPassport(const std::string& passportNumber) {
    ListNode* current = head;
    while (current != nullptr) {
        if (current->data.passportNumber == passportNumber && current->data.checkOutDate.empty()) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

std::vector<CheckInRecord> CheckInList::findRecordsByRoom(const std::string& roomNumber) {
    std::vector<CheckInRecord> records;
    ListNode* current = head;
    while (current != nullptr) {
        // Find only currently active occupants
        if (current->data.roomNumber == roomNumber && current->data.checkOutDate.empty()) {
            records.push_back(current->data);
        }
        current = current->next;
    }
    return records;
}

// MODIFIED: Counts only guests currently in the room
int CheckInList::countGuestsInRoom(const std::string& roomNumber) {
    int count = 0;
    ListNode* current = head;
    while (current != nullptr) {
        if (current->data.roomNumber == roomNumber && current->data.checkOutDate.empty()) {
            count++;
        }
        current = current->next;
    }
    return count;
}

// MODIFIED: Displays full history
void CheckInList::displayAllRecords() {
    std::cout << "\n--- Full Accommodation History ---" << std::endl;
    if (head == nullptr) {
        std::cout << "No accommodation records found." << std::endl;
    } else {
        ListNode* current = head;
        while (current != nullptr) {
            std::cout << "Room: " << current->data.roomNumber
                      << ", Passport: " << current->data.passportNumber
                      << ", Check-In: " << current->data.checkInDate;
            if (current->data.checkOutDate.empty()) {
                std::cout << ", Status: Currently Staying" << std::endl;
            } else {
                std::cout << ", Check-Out: " << current->data.checkOutDate << std::endl;
            }
            current = current->next;
        }
    }
    std::cout << "--------------------------------" << std::endl;
}

void CheckInList::clearAll() {
    ListNode* current = head;
    ListNode* nextNode = nullptr;
    while (current != nullptr) {
        nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

// MODIFIED: Checks if a guest has an active check-in
bool CheckInList::isGuestCheckedIn(const std::string& passportNumber) {
    return findRecordByPassport(passportNumber) != nullptr;
}