#ifndef HOTELROOM_H
#define HOTELROOM_H

#include <string>
#include <vector>

// Structure for hotel room data
struct HotelRoom {
    std::string roomNumber;
    int capacity;
    int numberOfRooms;
    bool hasBathroom;
    std::string equipment;
};

// Node for the AVL tree
struct AVLNode {
    HotelRoom data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

// AVL Tree class for hotel rooms
class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* N);
    int max(int a, int b);
    AVLNode* newNode(const HotelRoom& room);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);
    int getBalance(AVLNode* N);
    AVLNode* insert(AVLNode* node, const HotelRoom& room);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* deleteNode(AVLNode* root, const std::string& roomNumber);
    void preOrder(AVLNode* root);
    void clear(AVLNode* node);

    // Helper for searching by equipment
    void searchByEquipmentRecursive(AVLNode* node, const std::string& query, std::vector<HotelRoom>& results);
    // Boyer-Moore search algorithm
    bool boyerMooreSearch(const std::string& text, const std::string& pattern);


public:
    AVLTree();
    void addRoom(const HotelRoom& room);
    bool removeRoom(const std::string& roomNumber);
    HotelRoom* findRoom(const std::string& roomNumber);
    std::vector<HotelRoom> findRoomsByEquipment(const std::string& equipmentQuery);
    void displayAllRooms();
    void clearAll();
};

#endif // HOTELROOM_H
