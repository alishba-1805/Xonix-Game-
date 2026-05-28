/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef SCOREHEAP_H
#define SCOREHEAP_H

#include <string>
using namespace std;

// Score entry for leaderboard
struct ScoreEntry {
    string username;
    int score;
    
    ScoreEntry() : username(""), score(0) {}
    ScoreEntry(string name, int s) : username(name), score(s) {}
};

// Min-heap implementation for top-10 leaderboard
// Maintains smallest score at root, allowing efficient top-K tracking
class ScoreHeap {
private:
    static const int MAX_SIZE = 10;
    ScoreEntry heap[MAX_SIZE];
    int count;
    
    // Heap navigation formulas
    int parent(int i) {
        return (i - 1) / 2;
    }
    
    int leftChild(int i) {
        return 2 * i + 1;
    }
    
    int rightChild(int i) {
        return 2 * i + 2;
    }
    
    // Restore heap property after insertion (bubble up)
    void heapifyUp(int index) {
        while (index > 0 && heap[index].score < heap[parent(index)].score) {
            ScoreEntry temp = heap[index];
            heap[index] = heap[parent(index)];
            heap[parent(index)] = temp;
            
            index = parent(index);
        }
    }
    
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);
        
        if (left < count && heap[left].score < heap[smallest].score) {
            smallest = left;
        }
        
        if (right < count && heap[right].score < heap[smallest].score) {
            smallest = right;
        }
        
        if (smallest != index) {
            ScoreEntry temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;
            
            heapifyDown(smallest);
        }
    }

public:
    ScoreHeap() : count(0) {}
    
    void insert(string name, int score) {
        if (count < MAX_SIZE) {
            heap[count] = ScoreEntry(name, score);
            heapifyUp(count);
            count++;
        } else if (score > heap[0].score) {
            heap[0] = ScoreEntry(name, score);
            heapifyDown(0);
        }
    }
    
    ScoreEntry* getSortedArray() {
        ScoreEntry* sorted = new ScoreEntry[count];
        for (int i = 0; i < count; i++) {
            sorted[i] = heap[i];
        }
        
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (sorted[j].score < sorted[j + 1].score) {
                    ScoreEntry temp = sorted[j];
                    sorted[j] = sorted[j + 1];
                    sorted[j + 1] = temp;
                }
            }
        }
        
        return sorted;
    }
    
    int size() {
        return count;
    }
};

#endif
