/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef MOVEHISTORY_H
#define MOVEHISTORY_H

#include "Board.h"
#include "TileList.h"

// Snapshot of complete game state at a moment in time
struct MoveSnapshot {
    int playerX, playerY;
    int playerDX, playerDY;
    int playerScore;
    int playerLives;
    TileList capturedTiles;
    TileList trail;
    int enemyPositions[5][2]; // [enemy][x,y]
    int enemyDirections[5][2]; // [enemy][dx,dy]
    
    MoveSnapshot() : playerX(0), playerY(0), playerDX(0), playerDY(0),
                     playerScore(0), playerLives(3) {
        for (int i = 0; i < 5; i++) {
            enemyPositions[i][0] = 0;
            enemyPositions[i][1] = 0;
            enemyDirections[i][0] = 0;
            enemyDirections[i][1] = 0;
        }
    }
    
    // Deep copy constructor
    MoveSnapshot(const MoveSnapshot& other) {
        playerX = other.playerX;
        playerY = other.playerY;
        playerDX = other.playerDX;
        playerDY = other.playerDY;
        playerScore = other.playerScore;
        playerLives = other.playerLives;
        
        // Copy tile lists
        PointNode* current = other.capturedTiles.getHead();
        while (current) {
            capturedTiles.add(current->x, current->y);
            current = current->next;
        }
        
        current = other.trail.getHead();
        while (current) {
            trail.add(current->x, current->y);
            current = current->next;
        }
        
        for (int i = 0; i < 5; i++) {
            enemyPositions[i][0] = other.enemyPositions[i][0];
            enemyPositions[i][1] = other.enemyPositions[i][1];
            enemyDirections[i][0] = other.enemyDirections[i][0];
            enemyDirections[i][1] = other.enemyDirections[i][1];
        }
    }
};

// Stack node for move history
struct HistoryNode {
    MoveSnapshot snapshot;
    HistoryNode* next;
    
    HistoryNode(const MoveSnapshot& snap) : snapshot(snap), next(nullptr) {}
};

// Stack-based undo/redo system
class MoveHistory {
private:
    HistoryNode* undoStack;
    HistoryNode* redoStack;
    int undoCount;
    int redoCount;
    static const int MAX_HISTORY = 50; // Limit to prevent memory issues
    
public:
    MoveHistory() : undoStack(nullptr), redoStack(nullptr), 
                    undoCount(0), redoCount(0) {}
    
    ~MoveHistory() {
        clearStack(undoStack);
        clearStack(redoStack);
    }
    
    void clearStack(HistoryNode*& stack) {
        while (stack) {
            HistoryNode* temp = stack;
            stack = stack->next;
            delete temp;
        }
    }
    
    // Save current state (call after each significant move)
    void pushState(const MoveSnapshot& snapshot) {
        // Clear redo stack when new action is taken
        clearStack(redoStack);
        redoCount = 0;
        
        HistoryNode* newNode = new HistoryNode(snapshot);
        newNode->next = undoStack;
        undoStack = newNode;
        undoCount++;
        
        // Limit stack size to prevent memory overflow
        if (undoCount > MAX_HISTORY) {
            HistoryNode* current = undoStack;
            HistoryNode* prev = nullptr;
            int count = 0;
            
            while (current->next && count < MAX_HISTORY - 1) {
                prev = current;
                current = current->next;
                count++;
            }
            
            if (prev) {
                prev->next = nullptr;
                delete current;
                undoCount--;
            }
        }
    }
    
    // Restore previous state
    MoveSnapshot* undo() {
        if (!undoStack) return nullptr;
        
        // Move top of undo stack to redo stack
        HistoryNode* node = undoStack;
        undoStack = undoStack->next;
        undoCount--;
        
        node->next = redoStack;
        redoStack = node;
        redoCount++;
        
        // Return previous state (new top of undo stack)
        if (undoStack) {
            return &undoStack->snapshot;
        }
        return nullptr;
    }
    
    // Restore next state
    MoveSnapshot* redo() {
        if (!redoStack) return nullptr;
        
        // Move top of redo stack back to undo stack
        HistoryNode* node = redoStack;
        redoStack = redoStack->next;
        redoCount--;
        
        node->next = undoStack;
        undoStack = node;
        undoCount++;
        
        return &undoStack->snapshot;
    }
    
    bool canUndo() const { return undoStack != nullptr; }
    bool canRedo() const { return redoStack != nullptr; }
    int getUndoCount() const { return undoCount; }
    int getRedoCount() const { return redoCount; }
    
    void clear() {
        clearStack(undoStack);
        clearStack(redoStack);
        undoCount = 0;
        redoCount = 0;
    }
};

#endif
