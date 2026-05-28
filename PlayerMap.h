/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef PLAYERMAP_H
#define PLAYERMAP_H

#include <string>
using namespace std;

class Player;

// Hash table implementation for O(1) user authentication
// Uses chaining (linked lists) to handle collisions
// Hash function: sum of ASCII values modulo table size
class PlayerMap {
private:
    static const int TABLE_SIZE = 100; // Prime number would be better for distribution
    
    // Node for chaining in hash table
    struct HashNode {
        string key;
        Player* value;
        HashNode* next;
        
        HashNode(string k, Player* v) : key(k), value(v), next(nullptr) {}
    };
    
    HashNode* table[TABLE_SIZE];
    
    // Simple hash function - sum ASCII values mod table size
    int hash(string key) {
        int sum = 0;
        for (int i = 0; i < key.length(); i++) {
            sum += (int)key[i];
        }
        return sum % TABLE_SIZE;
    }

public:
    PlayerMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }
    
    ~PlayerMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
    
    void insert(string key, Player* p) {
        int index = hash(key);
        
        HashNode* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                current->value = p;
                return;
            }
            current = current->next;
        }
        
        HashNode* newNode = new HashNode(key, p);
        newNode->next = table[index];
        table[index] = newNode;
    }
    
    Player* search(string key) {
        int index = hash(key);
        
        HashNode* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        
        return nullptr;
    }
};

#endif
