/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef MATCHQUEUE_H
#define MATCHQUEUE_H

#include "MatchmakingHeap.h"

class Player;

class MatchQueue {
private:
    struct QueueNode {
        Player* player;
        QueueNode* next;
        
        QueueNode(Player* p) : player(p), next(nullptr) {}
    };
    
    QueueNode* head;
    
    // Advanced matchmaking heap
    MatchmakingHeap* advancedQueue;

public:
    MatchQueue() : head(nullptr), advancedQueue(nullptr) {}
    
    ~MatchQueue() {
        while (head != nullptr) {
            QueueNode* temp = head;
            head = head->next;
            delete temp;
        }
        if (advancedQueue) delete advancedQueue;
    }
    
    void enqueue(Player* p);
    
    Player* dequeue() {
        if (head == nullptr) {
            return nullptr;
        }
        
        QueueNode* temp = head;
        Player* player = head->player;
        head = head->next;
        delete temp;
        
        return player;
    }
    
    bool isEmpty() {
        return head == nullptr;
    }
    
    int getCount() {
        int count = 0;
        QueueNode* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
    
    Player* peek() {
        if (head == nullptr) return nullptr;
        return head->player;
    }
    
    void getWaitingPlayers(Player** players, int& count) {
        count = 0;
        QueueNode* current = head;
        while (current != nullptr && count < 10) {
            players[count] = current->player;
            count++;
            current = current->next;
        }
    }
    
    // ===== ADVANCED MATCHMAKING METHODS =====
    
    // Enable advanced skill-based matchmaking
    void enableAdvancedMatchmaking() {
        if (!advancedQueue) {
            advancedQueue = new MatchmakingHeap();
        }
    }
    
    // Add player to advanced queue (skill-based)
    bool useAdvancedQueue(Player* p, int gameMode = 0) {
        if (!advancedQueue) {
            return false;
        }
        return advancedQueue->enqueue(p, gameMode);
    }
    
    // Find best match for a player within skill range
    Player* findBestMatch(Player* p, int skillRange = 500) {
        if (!advancedQueue) {
            return nullptr;
        }
        return advancedQueue->findMatch(p, skillRange);
    }
    
    // Get next player in queue priority
    Player* getNextInPriority() {
        if (!advancedQueue) {
            return nullptr;
        }
        return advancedQueue->peek();
    }
    
    // Check if advanced queue is being used
    bool isAdvancedQueueActive() {
        return advancedQueue != nullptr && !advancedQueue->isEmpty();
    }
    
    // Get queue status for debugging
    void getAdvancedQueueStatus(MatchQueueEntry* entries, int& count) {
        if (advancedQueue) {
            advancedQueue->getQueueStatus(entries, count);
        } else {
            count = 0;
        }
    }
    
    // Clear advanced queue
    void clearAdvancedQueue() {
        if (advancedQueue) {
            advancedQueue->clear();
        }
    }
};

#endif
