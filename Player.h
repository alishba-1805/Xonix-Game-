/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <ctime>
#include <SFML/Window/Keyboard.hpp>
#include "FriendList.h"
#include "TileList.h"
#include "ThemeTree.h"

using namespace std;

// Player class - stores user credentials, game state, and statistics
class Player {
public:
    // Account information
    string username;
    string password;
    string email;           // Optional: player's email address
    string nickname;        // Optional: display name (defaults to username)
    string playerID;        // Unique player identifier
    time_t registrationTime; // Account creation timestamp
    
    // Position and movement
    int x;  // X coordinate in pixels
    int y;  // Y coordinate in pixels
    int dx; // X velocity
    int dy; // Y velocity
    
    // Game statistics
    int score;                    // Current game score
    int lives;                    // Remaining lives in current game
    int consecutiveBonusCount;    // Tracks bonus multiplier progression
    int powerUps;                 // Freeze power-up inventory count
    int lastPowerUpScore;         // Score milestone of last power-up earned
    int totalPoints;              // Cumulative points across all games
    int wins;                     // Total match wins
    int losses;                   // Total match losses
    int themeID;                  // Selected theme identifier (persisted)
    
    // Matchmaking and ranking system
    int eloRating;                // Skill-based rating (starts at 1000)
    int preferredGameMode;        // Player's preferred match type (0=casual, 1=ranked, 2=tournament)
    time_t lastMatchTime;         // Last completed match timestamp
    int winStreak;                // Current consecutive wins
    int maxWinStreak;             // Best win streak
    
    // Custom data structures for social features and save/load
    FriendList friends;   // Singly linked list of accepted friends
    FriendList requests;  // Singly linked list of pending friend requests
    
    TileList savedState;  // Doubly linked list for game state persistence
    
    sf::Color themeColor; // Player's selected theme color
    
    // Control keys configuration (allows multiple players on same keyboard)
    sf::Keyboard::Key keyUp;
    sf::Keyboard::Key keyDown;
    sf::Keyboard::Key keyLeft;
    sf::Keyboard::Key keyRight;

public:
    Player();
    Player(string uname, string pass);
    
    void setControls(sf::Keyboard::Key up, sf::Keyboard::Key down, 
                     sf::Keyboard::Key left, sf::Keyboard::Key right);
    
    void move();
    void stop();
    
    int getX() const { 
        return x;
     }
    int getY() const { 
        return y;
    }
    int getDX() const {
         return dx; 
        }
    int getDY() const { 
        return dy; 
    }
    int getScore() const { 
        return score;
     }
    int getLives() const {
         return lives; 
        }
    int getPowerUps() const { 
        return powerUps; 
    }
    int getConsecutiveBonusCount() const {
         return consecutiveBonusCount;
         }
    int getTotalPoints() const { 
        return totalPoints; 
    }
    int getWins() const { 
        return wins;
     }
    int getLosses() const { 
        return losses;
     }
    int getThemeID() const {
        return themeID;
    }
    sf::Color getThemeColor() const { 
        return themeColor; 
    }
    
    void setX(int newX) { 
        x = newX; 
    }
    void setThemeColor(sf::Color color) { 
        themeColor = color; 
    }
    void setY(int newY) {
         y = newY; 
        }
    void setDX(int newDX) {
         dx = newDX; 
        }
    void setDY(int newDY) { 
        dy = newDY; 
    }
    void setScore(int newScore) { 
        score = newScore; 
    }
    void setLives(int newLives) {
         lives = newLives; 
        }
    void setPowerUps(int count) { 
        powerUps = count;
     }
    void setConsecutiveBonusCount(int count) {
         consecutiveBonusCount = count;
         }
    void setTotalPoints(int points) {
         totalPoints = points;
         }
    void setWins(int w) {
         wins = w;
         }
    void setLosses(int l) { 
        losses = l; 
    }
    void setThemeID(int id) {
        themeID = id;
    }
    
    // ELO rating and matchmaking methods
    int getEloRating() const { 
        return eloRating; 
    }
    void setEloRating(int rating) { 
        eloRating = rating; 
    }
    
    int getPreferredGameMode() const { 
        return preferredGameMode; 
    }
    void setPreferredGameMode(int mode) { 
        preferredGameMode = mode; 
    }
    
    time_t getLastMatchTime() const { 
        return lastMatchTime; 
    }
    void setLastMatchTime(time_t time) { 
        lastMatchTime = time; 
    }
    
    int getWinStreak() const { 
        return winStreak; 
    }
    int getMaxWinStreak() const { 
        return maxWinStreak; 
    }
    
    void updateEloRating(int opponentElo, bool won);
    
    // Update match history and accumulate total points
    void recordWin() { 
        wins++; 
        totalPoints += score;
        winStreak++;
        if (winStreak > maxWinStreak) {
            maxWinStreak = winStreak;
        }
        lastMatchTime = time(nullptr);
    }
    void recordLoss() { 
        losses++; 
        totalPoints += score;
        winStreak = 0;
        lastMatchTime = time(nullptr);
    }
    
    // Power-up management
    void addPowerUp() { 
        
        powerUps++;
     }
    bool usePowerUp() { 
        if (powerUps > 0) { 
            powerUps--; 
            return true; 
        } 
        return false; 
    }
};

#endif
