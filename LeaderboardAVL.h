/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef LEADERBOARDAVL_H
#define LEADERBOARDAVL_H

#include <string>
#include <iostream>

using namespace std;

struct LeaderboardEntry {
    string username;
    int score;
    int rank;
    string category; // "daily", "weekly", "alltime"
    
    LeaderboardEntry() : username(""), score(0), rank(0), category("alltime") {}
    LeaderboardEntry(string name, int s, string cat = "alltime") 
        : username(name), score(s), rank(0), category(cat) {}
};

struct AVLLeaderboardNode {
    LeaderboardEntry data;
    AVLLeaderboardNode* left;
    AVLLeaderboardNode* right;
    int height;
    
    AVLLeaderboardNode(LeaderboardEntry entry) 
        : data(entry), left(nullptr), right(nullptr), height(1) {}
};

class LeaderboardAVL {
private:
    AVLLeaderboardNode* root;
    int totalEntries;
    
    int getHeight(AVLLeaderboardNode* node) {
        return node ? node->height : 0;
    }
    
    int getBalance(AVLLeaderboardNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }
    
    void updateHeight(AVLLeaderboardNode* node) {
        if (!node) return;
        int lh = getHeight(node->left);
        int rh = getHeight(node->right);
        node->height = 1 + (lh > rh ? lh : rh);
    }
    
    AVLLeaderboardNode* rightRotate(AVLLeaderboardNode* y) {
        AVLLeaderboardNode* x = y->left;
        AVLLeaderboardNode* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        updateHeight(y);
        updateHeight(x);
        return x;
    }
    
    AVLLeaderboardNode* leftRotate(AVLLeaderboardNode* x) {
        AVLLeaderboardNode* y = x->right;
        AVLLeaderboardNode* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        updateHeight(x);
        updateHeight(y);
        return y;
    }
    
    AVLLeaderboardNode* insertHelper(AVLLeaderboardNode* node, 
                                      LeaderboardEntry entry) {
        if (!node) {
            totalEntries++;
            return new AVLLeaderboardNode(entry);
        }
        
        // Sort by score (descending), then username (ascending)
        if (entry.score > node->data.score ||
            (entry.score == node->data.score && 
             entry.username < node->data.username)) {
            node->left = insertHelper(node->left, entry);
        } else if (entry.score < node->data.score ||
                   (entry.score == node->data.score && 
                    entry.username > node->data.username)) {
            node->right = insertHelper(node->right, entry);
        } else {
            // Update existing entry
            node->data.score = entry.score;
            return node;
        }
        
        updateHeight(node);
        int balance = getBalance(node);
        
        // Left-Left
        if (balance > 1 && (entry.score > node->left->data.score ||
            (entry.score == node->left->data.score && 
             entry.username < node->left->data.username))) {
            return rightRotate(node);
        }
        
        // Right-Right
        if (balance < -1 && (entry.score < node->right->data.score ||
            (entry.score == node->right->data.score && 
             entry.username > node->right->data.username))) {
            return leftRotate(node);
        }
        
        // Left-Right
        if (balance > 1 && (entry.score < node->left->data.score ||
            (entry.score == node->left->data.score && 
             entry.username > node->left->data.username))) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        
        // Right-Left
        if (balance < -1 && (entry.score > node->right->data.score ||
            (entry.score == node->right->data.score && 
             entry.username < node->right->data.username))) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        
        return node;
    }
    
    void inOrderTraversal(AVLLeaderboardNode* node, 
                          LeaderboardEntry result[], int& index) {
        if (!node) return;
        
        inOrderTraversal(node->left, result, index);
        result[index] = node->data;
        result[index].rank = index + 1;
        index++;
        inOrderTraversal(node->right, result, index);
    }
    
    int getRankHelper(AVLLeaderboardNode* node, string username, int& rank) {
        if (!node) return -1;
        
        rank++;
        int found = getRankHelper(node->left, username, rank);
        if (found != -1) return found;
        
        if (node->data.username == username) return rank;
        
        return getRankHelper(node->right, username, rank);
    }
    
    void deleteTree(AVLLeaderboardNode* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    LeaderboardAVL() : root(nullptr), totalEntries(0) {}
    
    ~LeaderboardAVL() {
        deleteTree(root);
    }
    
    void insert(string username, int score, string category = "alltime") {
        LeaderboardEntry entry(username, score, category);
        root = insertHelper(root, entry);
    }
    
    // Get top N entries in O(n log n) time
    void getTopN(LeaderboardEntry result[], int n) {
        int index = 0;
        inOrderTraversal(root, result, index);
    }
    
    // Find player's rank in O(log n) average case
    int getRank(string username) {
        int rank = 0;
        return getRankHelper(root, username, rank);
    }
    
    int getTotalEntries() { return totalEntries; }
    
    void clear() {
        deleteTree(root);
        root = nullptr;
        totalEntries = 0;
    }
};

#endif
