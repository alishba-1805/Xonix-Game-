/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef FRIENDLIST_H
#define FRIENDLIST_H

#include <string>
#include <iostream>

using namespace std;

// Node structure for singly linked list - stores friend name and pointer to next node
struct FriendNode {
    string name;
    FriendNode* next;
    
    FriendNode(string n) : name(n), next(nullptr) {}
};

// Singly linked list implementation for managing friend relationships
// Provides O(n) insertion at tail, O(n) deletion, and O(n) search operations
class FriendList {
private:
    FriendNode* head; // Points to first node in the list

public:
    FriendList() : head(nullptr) {}
    
    ~FriendList() {
        clear();
    }
    
    // Insert new friend at the end of the list - maintains insertion order
    void insert(string name) {
        FriendNode* newNode = new FriendNode(name);
        
        if (head == nullptr) {
            head = newNode;
            return;
        }
        
        FriendNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    
    // Remove friend from list by traversing and unlinking the node
    void remove(string name) {
        if (head == nullptr) return;
        
        if (head->name == name) {
            FriendNode* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        
        FriendNode* current = head;
        while (current->next != nullptr && current->next->name != name) {
            current = current->next;
        }
        
        if (current->next != nullptr) {
            FriendNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
        }
    }
    
    // Check if a friend exists in the list - O(n) linear search
    bool contains(string name) {
        FriendNode* current = head;
        while (current != nullptr) {
            if (current->name == name) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
    
    // Convert linked list to CSV format string for file persistence
    string serialize() {
        if (head == nullptr) return "";
        
        string result = "";
        FriendNode* current = head;
        
        while (current != nullptr) {
            result += current->name;
            if (current->next != nullptr) {
                result += ",";
            }
            current = current->next;
        }
        
        return result;
    }
    
    void display() {
        if (head == nullptr) {
            cout << "No friends in list." << endl;
            return;
        }
        
        FriendNode* current = head;
        cout << "Friends: ";
        while (current != nullptr) {
            cout << current->name;
            if (current->next != nullptr) {
                cout << ", ";
            }
            current = current->next;
        }
        cout << endl;
    }
    
private:
    // Deallocate all nodes to prevent memory leaks
    void clear() {
        while (head != nullptr) {
            FriendNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

#endif
