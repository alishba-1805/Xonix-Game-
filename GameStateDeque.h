/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef GAMESTATEDEQUE_H
#define GAMESTATEDEQUE_H

#include "Board.h"
#include "TileList.h"
#include <deque>
#include <vector>
#include <iostream>

using namespace std;

struct TimelineNode {
    int moveNumber;
    TileList boardSnapshot;
    vector<int> enemyX;
    vector<int> enemyY;
    vector<int> enemyDirX;
    vector<int> enemyDirY;
    int playerX, playerY;
    int score;
    int enemyCount;
    TimelineNode* parent;
    vector<TimelineNode*> branches;
    
    TimelineNode() : moveNumber(0), playerX(0), playerY(0), score(0), 
                     enemyCount(0), parent(nullptr) {}
};

class GameStateDeque {
private:
    deque<TimelineNode*> mainTimeline;
    TimelineNode* currentNode;
    TimelineNode* root;
    int totalBranches;
    
    void deleteNode(TimelineNode* node) {
        if (!node) return;
        for (auto branch : node->branches) {
            deleteNode(branch);
        }
        delete node;
    }

public:
    GameStateDeque() : currentNode(nullptr), root(nullptr), totalBranches(1) {
        root = new TimelineNode();
        root->moveNumber = 0;
        currentNode = root;
        mainTimeline.push_back(root);
    }
    
    ~GameStateDeque() {
        deleteNode(root);
    }
    
    // Record move in O(1) - deque push_back operation
    void recordMove(TileList& board, vector<int>& enemyX, vector<int>& enemyY,
                    vector<int>& enemyDirX, vector<int>& enemyDirY,
                    int playerX, int playerY, int score, int enemyCount) {
        TimelineNode* newNode = new TimelineNode();
        newNode->moveNumber = currentNode->moveNumber + 1;
        newNode->boardSnapshot = board;
        newNode->enemyX = enemyX;
        newNode->enemyY = enemyY;
        newNode->enemyDirX = enemyDirX;
        newNode->enemyDirY = enemyDirY;
        newNode->playerX = playerX;
        newNode->playerY = playerY;
        newNode->score = score;
        newNode->enemyCount = enemyCount;
        newNode->parent = currentNode;
        
        currentNode->branches.push_back(newNode);
        mainTimeline.push_back(newNode);
        currentNode = newNode;
    }
    
    // Undo: Move pointer backward in O(1)
    bool undo(TileList& board, vector<int>& enemyX, vector<int>& enemyY,
              vector<int>& enemyDirX, vector<int>& enemyDirY,
              int& playerX, int& playerY, int& score) {
        if (!currentNode->parent) return false;
        
        currentNode = currentNode->parent;
        board = currentNode->boardSnapshot;
        enemyX = currentNode->enemyX;
        enemyY = currentNode->enemyY;
        enemyDirX = currentNode->enemyDirX;
        enemyDirY = currentNode->enemyDirY;
        playerX = currentNode->playerX;
        playerY = currentNode->playerY;
        score = currentNode->score;
        
        return true;
    }
    
    // Jump to specific branch in O(1)
    bool jumpToBranch(int branchIndex, TileList& board, vector<int>& enemyX,
                      vector<int>& enemyY, vector<int>& enemyDirX,
                      vector<int>& enemyDirY, int& playerX, int& playerY, int& score) {
        if (!currentNode->parent) return false;
        
        TimelineNode* parent = currentNode->parent;
        if (branchIndex < 0 || branchIndex >= parent->branches.size()) 
            return false;
        
        currentNode = parent->branches[branchIndex];
        board = currentNode->boardSnapshot;
        enemyX = currentNode->enemyX;
        enemyY = currentNode->enemyY;
        enemyDirX = currentNode->enemyDirX;
        enemyDirY = currentNode->enemyDirY;
        playerX = currentNode->playerX;
        playerY = currentNode->playerY;
        score = currentNode->score;
        totalBranches++;
        
        return true;
    }
    
    // Get available branches at current position
    int getAvailableBranches() {
        if (currentNode->parent)
            return currentNode->parent->branches.size();
        return 0;
    }
    
    // Get current move number
    int getCurrentMoveNumber() {
        return currentNode->moveNumber;
    }
    
    // Get total branches created
    int getTotalBranches() {
        return totalBranches;
    }
    
    // Clear entire history
    void clearHistory() {
        deleteNode(root);
        root = new TimelineNode();
        currentNode = root;
        mainTimeline.clear();
        mainTimeline.push_back(root);
        totalBranches = 1;
    }
    
    // Get timeline path from root to current
    int getTimelinePath(int path[]) {
        vector<int> pathVec;
        TimelineNode* node = currentNode;
        
        while (node->parent) {
            TimelineNode* parent = node->parent;
            for (int i = 0; i < parent->branches.size(); i++) {
                if (parent->branches[i] == node) {
                    pathVec.push_back(i);
                    break;
                }
            }
            node = parent;
        }
        
        int size = pathVec.size();
        for (int i = 0; i < size; i++) {
            path[i] = pathVec[size - 1 - i];
        }
        return size;
    }
    
    // Can undo check
    bool canUndo() {
        return currentNode->parent != nullptr;
    }
    
    // Get main timeline size
    int getMainTimelineSize() {
        return mainTimeline.size();
    }
};

#endif
