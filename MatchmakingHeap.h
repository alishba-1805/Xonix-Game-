/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef MATCHMAKINGHEAP_H
#define MATCHMAKINGHEAP_H

#include "Player.h"
#include <ctime>
#include <cmath>
#include <iostream>

using namespace std;

// Matchmaking criteria weights
struct MatchCriteria {
    float skillWeight = 0.5f;      // ELO/rating importance
    float waitTimeWeight = 0.3f;   // Queue time importance
    float latencyWeight = 0.2f;    // Connection quality
};

// Enhanced player entry with matchmaking metadata
struct MatchQueueEntry {
    Player* player;
    time_t queueTime;          // When player joined queue
    int skillRating;           // ELO-like rating
    int preferredGameMode;     // 0=casual, 1=ranked, 2=tournament
    int latency;               // Network latency (ms)
    
    MatchQueueEntry() : player(nullptr), queueTime(0), skillRating(1000),
                        preferredGameMode(0), latency(50) {}
    
    MatchQueueEntry(Player* p, int mode = 0) 
        : player(p), queueTime(time(nullptr)), preferredGameMode(mode), latency(0) {
        if (p) {
            skillRating = p->getTotalPoints();
            latency = 50 + (rand() % 100); // Simulated 50-150ms
        }
    }
    
    // Calculate priority score (lower = higher priority)
    // Higher wait time and lower skill difference = higher priority
    float getPriority(time_t currentTime, const MatchCriteria& criteria) const {
        float waitTime = difftime(currentTime, queueTime);
        float normalizedWait = waitTime / 60.0f; // Normalize to minutes
        
        // Priority increases with wait time (waited longer = higher priority)
        // Skill component ranges 0-1
        float skillComponent = skillRating / 10000.0f;
        
        // Lower value = higher priority
        return (skillComponent * criteria.skillWeight) - 
               (normalizedWait * criteria.waitTimeWeight);
    }
};

// Priority queue for advanced matchmaking using min-heap
class MatchmakingHeap {
private:
    static const int MAX_QUEUE_SIZE = 100;
    MatchQueueEntry heap[MAX_QUEUE_SIZE];
    int size;
    MatchCriteria criteria;
    
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }
    
    // Bubble up - restore heap property after insertion
    void heapifyUp(int index) {
        time_t now = time(nullptr);
        while (index > 0) {
            int p = parent(index);
            if (heap[index].getPriority(now, criteria) < 
                heap[p].getPriority(now, criteria)) {
                swap(heap[index], heap[p]);
                index = p;
            } else break;
        }
    }
    
    // Bubble down - restore heap property after removal
    void heapifyDown(int index) {
        time_t now = time(nullptr);
        while (true) {
            int smallest = index;
            int left = leftChild(index);
            int right = rightChild(index);
            
            if (left < size && heap[left].getPriority(now, criteria) < 
                heap[smallest].getPriority(now, criteria))
                smallest = left;
                
            if (right < size && heap[right].getPriority(now, criteria) < 
                heap[smallest].getPriority(now, criteria))
                smallest = right;
                
            if (smallest != index) {
                swap(heap[index], heap[smallest]);
                index = smallest;
            } else break;
        }
    }
    
    void swap(MatchQueueEntry& a, MatchQueueEntry& b) {
        MatchQueueEntry temp = a;
        a = b;
        b = temp;
    }

public:
    MatchmakingHeap() : size(0) {}
    
    // Add player to matchmaking queue
    bool enqueue(Player* player, int gameMode = 0) {
        if (size >= MAX_QUEUE_SIZE) {
            cerr << "Matchmaking queue is full!\n";
            return false;
        }
        
        heap[size] = MatchQueueEntry(player, gameMode);
        heapifyUp(size);
        size++;
        
        cout << "Player " << player->username << " added to matchmaking queue.\n";
        cout << "Queue size: " << size << "\n";
        return true;
    }
    
    // Remove and return highest priority player
    Player* dequeue() {
        if (size == 0) return nullptr;
        
        Player* result = heap[0].player;
        size--;
        heap[0] = heap[size];
        if (size > 0) heapifyDown(0);
        
        return result;
    }
    
    // Find best match for a player within skill range
    // Returns matched player and removes both from queue
    Player* findMatch(Player* player, int skillRange = 500) {
        if (size < 2) return nullptr;
        
        int targetSkill = player->getTotalPoints();
        int bestIndex = -1;
        int smallestDiff = skillRange + 1;
        
        // Linear search for closest skill match (O(n))
        for (int i = 0; i < size; i++) {
            if (heap[i].player != player) {
                int diff = abs(heap[i].skillRating - targetSkill);
                if (diff < smallestDiff) {
                    smallestDiff = diff;
                    bestIndex = i;
                }
            }
        }
        
        if (bestIndex == -1 || smallestDiff > skillRange) {
            cout << "No suitable opponent found within skill range.\n";
            return nullptr;
        }
        
        // Remove matched player from queue
        Player* matched = heap[bestIndex].player;
        size--;
        heap[bestIndex] = heap[size];
        if (bestIndex < size) heapifyDown(bestIndex);
        
        cout << "Match found! Skill difference: " << smallestDiff << "\n";
        return matched;
    }
    
    // Get player at top of queue (highest priority)
    Player* peek() {
        if (size == 0) return nullptr;
        return heap[0].player;
    }
    
    // Get the priority score of top player
    float getTopPriority() {
        if (size == 0) return -1.0f;
        return heap[0].getPriority(time(nullptr), criteria);
    }
    
    bool isEmpty() { return size == 0; }
    int getCount() { return size; }
    
    // Adjust matchmaking criteria weights
    void setCriteria(float skill, float wait, float latency) {
        criteria.skillWeight = skill;
        criteria.waitTimeWeight = wait;
        criteria.latencyWeight = latency;
        
        // Reheapify after criteria change
        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }
    
    // Get all players waiting in queue (for debugging/display)
    void getQueueStatus(MatchQueueEntry* entries, int& count) {
        count = 0;
        time_t now = time(nullptr);
        for (int i = 0; i < size && count < 10; i++) {
            entries[count] = heap[i];
            count++;
        }
    }
    
    // Clear queue
    void clear() {
        size = 0;
    }
};

#endif
