#ifndef CHECKIN_H
#define CHECKIN_H

#include <string>
#include <vector>

struct CheckInRecord {
    std::string passportNumber;
    std::string roomNumber;
    std::string checkInDate;
    std::string checkOutDate; 
};

struct ListNode {
    CheckInRecord data;
    ListNode* next;
};

class CheckInList {
private:
    ListNode* head;
    ListNode* sortedInsert(ListNode* sortedHead, ListNode* newNode);

public:
    CheckInList();
    ~CheckInList();

    void addRecord(const CheckInRecord& record);
    bool registerCheckOut(const std::string& passportNumber, const std::string& roomNumber, const std::string& checkOutDate);
    bool removeRecord(const std::string& passportNumber, const std::string& roomNumber);
    CheckInRecord* findRecordByPassport(const std::string& passportNumber);
    std::vector<CheckInRecord> findRecordsByRoom(const std::string& roomNumber);
    int countGuestsInRoom(const std::string& roomNumber);
    void displayAllRecords();
    void clearAll();
    bool isGuestCheckedIn(const std::string& passportNumber);
};

#endif 