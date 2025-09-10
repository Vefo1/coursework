#include "HotelRoom.h"
#include <iostream>
#include <algorithm>
#include <map>

AVLTree::AVLTree() : root(nullptr) {}

int AVLTree::height(AVLNode* N) {
    if (N == nullptr) return 0;
    return N->height;
}

int AVLTree::max(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* AVLTree::newNode(const HotelRoom& room) {
    AVLNode* node = new AVLNode();
    node->data = room;
    node->left = nullptr;
    node->right = nullptr;
    node->height = 1;
    return node;
}

AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int AVLTree::getBalance(AVLNode* N) {
    if (N == nullptr) return 0;
    return height(N->left) - height(N->right);
}

AVLNode* AVLTree::insert(AVLNode* node, const HotelRoom& room) {
    if (node == nullptr) return newNode(room);

    if (room.roomNumber < node->data.roomNumber)
        node->left = insert(node->left, room);
    else if (room.roomNumber > node->data.roomNumber)
        node->right = insert(node->right, room);
    else {
        std::cout << "Error: Room with this number already exists." << std::endl;
        return node;
    }

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && room.roomNumber < node->left->data.roomNumber)
        return rightRotate(node);
    if (balance < -1 && room.roomNumber > node->right->data.roomNumber)
        return leftRotate(node);
    if (balance > 1 && room.roomNumber > node->left->data.roomNumber) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && room.roomNumber < node->right->data.roomNumber) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

AVLNode* AVLTree::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

AVLNode* AVLTree::deleteNode(AVLNode* root, const std::string& roomNumber) {
    if (root == nullptr) return root;

    if (roomNumber < root->data.roomNumber)
        root->left = deleteNode(root->left, roomNumber);
    else if (roomNumber > root->data.roomNumber)
        root->right = deleteNode(root->right, roomNumber);
    else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            AVLNode* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data.roomNumber);
        }
    }

    if (root == nullptr) return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}


void AVLTree::addRoom(const HotelRoom& room) {
    root = insert(root, room);
}

bool AVLTree::removeRoom(const std::string& roomNumber) {
    if(findRoom(roomNumber) == nullptr) return false;
    root = deleteNode(root, roomNumber);
    return true;
}

HotelRoom* AVLTree::findRoom(const std::string& roomNumber) {
    AVLNode* current = root;
    while (current != nullptr) {
        if (roomNumber == current->data.roomNumber) {
            return &(current->data);
        } else if (roomNumber < current->data.roomNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
}

// Boyer-Moore search implementation
bool AVLTree::boyerMooreSearch(const std::string& text, const std::string& pattern) {
    int n = text.length();
    int m = pattern.length();
    if (m == 0) return true;
    if (n < m) return false;

    std::map<char, int> badChar;
    for (int i = 0; i < m; i++) {
        badChar[pattern[i]] = i;
    }

    int s = 0;
    while (s <= (n - m)) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) {
            j--;
        }
        if (j < 0) {
            return true; // Pattern found
        } else {
            int bc = (badChar.find(text[s + j]) != badChar.end()) ? badChar[text[s + j]] : -1;
            s += std::max(1, j - bc);
        }
    }
    return false;
}


void AVLTree::searchByEquipmentRecursive(AVLNode* node, const std::string& query, std::vector<HotelRoom>& results) {
    if (node == nullptr) return;

    // Pre-order traversal
    if (boyerMooreSearch(node->data.equipment, query)) {
        results.push_back(node->data);
    }
    searchByEquipmentRecursive(node->left, query, results);
    searchByEquipmentRecursive(node->right, query, results);
}


std::vector<HotelRoom> AVLTree::findRoomsByEquipment(const std::string& equipmentQuery) {
    std::vector<HotelRoom> results;
    searchByEquipmentRecursive(root, equipmentQuery, results);
    return results;
}

void AVLTree::preOrder(AVLNode* node) {
    if (node != nullptr) {
        std::cout << "Room: " << node->data.roomNumber << ", Capacity: " << node->data.capacity << std::endl;
        preOrder(node->left);
        preOrder(node->right);
    }
}

void AVLTree::displayAllRooms() {
    std::cout << "\n--- All Hotel Rooms (Pre-order traversal) ---" << std::endl;
    if (root == nullptr) {
        std::cout << "No rooms are available." << std::endl;
    } else {
        preOrder(root);
    }
    std::cout << "---------------------------------------------" << std::endl;
}

void AVLTree::clear(AVLNode* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

void AVLTree::clearAll() {
    clear(root);
    root = nullptr;
    std::cout << "All room data has been cleared." << std::endl;
}
