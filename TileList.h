/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef TILELIST_H
#define TILELIST_H

struct PointNode {
    int x;
    int y;
    PointNode* next;
    
    PointNode(int xCoord, int yCoord) : x(xCoord), y(yCoord), next(nullptr) {}
};

class TileList {
private:
    PointNode* head;

public:
    TileList() : head(nullptr) {}
    
    ~TileList() {
        clear();
    }
    
    void add(int x, int y) {
        PointNode* newNode = new PointNode(x, y);
        newNode->next = head;
        head = newNode;
    }
    
    PointNode* getHead() {
        return head;
    }
    
    PointNode* getHead() const {
        return head;
    }
    
    void clear() {
        while (head != nullptr) {
            PointNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

#endif
