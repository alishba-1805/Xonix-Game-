/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef TOURNAMENTMANAGER_H
#define TOURNAMENTMANAGER_H

#include "TournamentBracket.h"
#include <iostream>
#include <iomanip>

using namespace std;

class TournamentManager {
private:
    TournamentBracket bracket;
    bool isActive;
    int currentRound;
    int matchesCompletedInRound;
    int totalMatchesInRound;

public:
    TournamentManager() : isActive(false), currentRound(0), 
                         matchesCompletedInRound(0), totalMatchesInRound(0) {}
    
    void startTournament(Player** players, int count) {
        if (count < 2) {
            cerr << "Need at least 2 players for tournament!\n";
            return;
        }
        
        bracket.initialize(players, count);
        isActive = true;
        currentRound = bracket.getTotalRounds() - 1;
        matchesCompletedInRound = 0;
        
        cout << "\n" << string(60, '=') << "\n";
        cout << "TOURNAMENT STARTED\n";
        cout << string(60, '=') << "\n";
        cout << "Total Players: " << count << "\n";
        cout << "Total Rounds: " << bracket.getTotalRounds() << "\n";
        cout << "Bracket Type: Single Elimination\n";
        cout << string(60, '=') << "\n";
        
        displayBracket();
    }
    
    bool recordMatch(int round, int matchNum, Player* winner, 
                    int score1, int score2) {
        if (!isActive) {
            cout << "No active tournament!\n";
            return false;
        }
        
        if (bracket.recordMatchResult(round, matchNum, winner, score1, score2)) {
            cout << "\n✓ Match recorded: " << winner->username << " wins!\n";
            matchesCompletedInRound++;
            
            // Check if tournament is complete
            Player* champion = bracket.getChampion();
            if (champion) {
                cout << "\n" << string(60, '=') << "\n";
                cout << "🏆 TOURNAMENT CHAMPION 🏆\n";
                cout << string(60, '=') << "\n";
                cout << "Champion: " << champion->username << "\n";
                cout << "Total Wins: " << champion->getWins() << "\n";
                cout << string(60, '=') << "\n";
                isActive = false;
            } else {
                displayBracket();
            }
            
            return true;
        } else {
            cout << "Failed to record match!\n";
            return false;
        }
    }
    
    void displayBracket() {
        bracket.displayBracket();
    }
    
    bool isTournamentActive() { return isActive; }
    
    int getRound() { return currentRound; }
    int getTotalRounds() { return bracket.getTotalRounds(); }
    int getTotalPlayers() { return bracket.getTotalPlayers(); }
    
    Player* getChampion() {
        return bracket.getChampion();
    }
    
    // Get all matches in a round for display
    void getMatchesInRound(int round, Match* matches, int& count) {
        bracket.getMatchesInRound(bracket.getRoot(), round, matches, count);
    }
};

#endif
