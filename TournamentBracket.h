/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef TOURNAMENTBRACKET_H
#define TOURNAMENTBRACKET_H

#include "Player.h"
#include <string>
#include <cmath>
#include <iostream>

using namespace std;

// Match result for tournament progression
struct Match {
    Player* player1;
    Player* player2;
    Player* winner;
    int player1Score;
    int player2Score;
    bool isComplete;
    
    Match() : player1(nullptr), player2(nullptr), winner(nullptr),
              player1Score(0), player2Score(0), isComplete(false) {}
};

// Binary tree node for tournament bracket
struct BracketNode {
    Match match;
    int round;           // 0=finals, 1=semifinals, 2=quarterfinals, etc.
    int positionInRound; // 0-based index within round
    
    BracketNode* left;   // Winner advances from left child
    BracketNode* right;  // Winner advances from right child
    BracketNode* parent; // Next match winner advances to
    
    BracketNode() : round(0), positionInRound(0), 
                    left(nullptr), right(nullptr), parent(nullptr) {}
};

class TournamentBracket {
private:
    BracketNode* root;
    int totalPlayers;
    int totalRounds;
    
    // Calculate tournament size (next power of 2)
    int getNextPowerOf2(int n) {
        int power = 1;
        while (power < n) power *= 2;
        return power;
    }
    
    // Build complete binary tree recursively
    BracketNode* buildTree(int round, int position, int maxRound) {
        if (round > maxRound) return nullptr;
        
        BracketNode* node = new BracketNode();
        node->round = round;
        node->positionInRound = position;
        
        if (round < maxRound) {
            node->left = buildTree(round + 1, position * 2, maxRound);
            node->right = buildTree(round + 1, position * 2 + 1, maxRound);
            
            if (node->left) node->left->parent = node;
            if (node->right) node->right->parent = node;
        }
        
        return node;
    }
    
    // Fill leaf nodes with players
    void assignPlayersToLeaves(BracketNode* node, Player** players, int& index) {
        if (!node) return;
        
        if (!node->left && !node->right) { // Leaf node
            if (index < totalPlayers) {
                node->match.player1 = players[index++];
            }
            if (index < totalPlayers) {
                node->match.player2 = players[index++];
            }
        }
        
        assignPlayersToLeaves(node->left, players, index);
        assignPlayersToLeaves(node->right, players, index);
    }
    
    void deleteTree(BracketNode* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    TournamentBracket() : root(nullptr), totalPlayers(0), totalRounds(0) {}
    
    ~TournamentBracket() {
        deleteTree(root);
    }
    
    // Initialize bracket with player array
    void initialize(Player** players, int count) {
        if (root) deleteTree(root);
        
        totalPlayers = count;
        int bracketSize = getNextPowerOf2(count);
        totalRounds = 0;
        int temp = bracketSize;
        while (temp > 1) {
            totalRounds++;
            temp /= 2;
        }
        
        root = buildTree(0, 0, totalRounds - 1);
        
        int index = 0;
        assignPlayersToLeaves(root, players, index);
    }
    
    // Record match result and advance winner
    bool recordMatchResult(int round, int position, Player* winner, 
                          int score1, int score2) {
        BracketNode* node = findMatch(root, round, position);
        if (!node || node->match.isComplete) return false;
        
        node->match.winner = winner;
        node->match.player1Score = score1;
        node->match.player2Score = score2;
        node->match.isComplete = true;
        
        // Advance winner to next round
        if (node->parent) {
            if (node->parent->left == node) {
                node->parent->match.player1 = winner;
            } else {
                node->parent->match.player2 = winner;
            }
        }
        
        return true;
    }
    
    BracketNode* findMatch(BracketNode* node, int round, int position) {
        if (!node) return nullptr;
        if (node->round == round && node->positionInRound == position) {
            return node;
        }
        
        BracketNode* found = findMatch(node->left, round, position);
        if (found) return found;
        return findMatch(node->right, round, position);
    }
    
    // Get all matches in a specific round
    void getMatchesInRound(BracketNode* node, int targetRound, 
                           Match matches[], int& count) {
        if (!node) return;
        
        if (node->round == targetRound) {
            matches[count++] = node->match;
        }
        
        getMatchesInRound(node->left, targetRound, matches, count);
        getMatchesInRound(node->right, targetRound, matches, count);
    }
    
    Player* getChampion() {
        if (root && root->match.isComplete) {
            return root->match.winner;
        }
        return nullptr;
    }
    
    int getTotalRounds() { return totalRounds; }
    int getTotalPlayers() { return totalPlayers; }
    
    BracketNode* getRoot() { return root; }
    
    // Display bracket (text-based visualization)
    void displayBracket() {
        for (int r = totalRounds - 1; r >= 0; r--) {
            Match matches[64];
            int count = 0;
            getMatchesInRound(root, r, matches, count);
            
            string roundName;
            if (r == 0) roundName = "FINALS";
            else if (r == 1) roundName = "SEMIFINALS";
            else if (r == 2) roundName = "QUARTERFINALS";
            else roundName = "ROUND " + to_string(totalRounds - r);
            
            cout << "\n=== " << roundName << " ===\n";
            for (int i = 0; i < count; i++) {
                cout << "Match " << (i + 1) << ": ";
                if (matches[i].player1) {
                    cout << matches[i].player1->username;
                } else {
                    cout << "TBD";
                }
                cout << " vs ";
                if (matches[i].player2) {
                    cout << matches[i].player2->username;
                } else {
                    cout << "TBD";
                }
                
                if (matches[i].isComplete) {
                    cout << " | Winner: " << matches[i].winner->username;
                    cout << " (" << matches[i].player1Score << "-" 
                         << matches[i].player2Score << ")";
                }
                cout << "\n";
            }
        }
    }
};

#endif
