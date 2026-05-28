/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef PLAYERARRAY_H
#define PLAYERARRAY_H

class Player;

class PlayerArray {
private:
    Player** data;
    int capacity;
    int count;

    void resize() {
        capacity *= 2;
        Player** newData = new Player*[capacity];
        
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        
        delete[] data;
        data = newData;
    }

public:
    PlayerArray() : capacity(10), count(0) {
        data = new Player*[capacity];
    }
    
    ~PlayerArray() {
        delete[] data;
    }
    
    void push_back(Player* p) {
        if (count >= capacity) {
            resize();
        }
        data[count] = p;
        count++;
    }
    
    Player* get(int index) {
        if (index >= 0 && index < count) {
            return data[index];
        }
        return nullptr;
    }
    
    int size() {
        return count;
    }
    
    void remove(int index) {
        if (index < 0 || index >= count) {
            return;
        }
        
        for (int i = index; i < count - 1; i++) {
            data[i] = data[i + 1];
        }
        
        count--;
    }
};

#endif
