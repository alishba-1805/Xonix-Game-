/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <string>
#include <ctime>
#include "TileList.h"
#include "Board.h"
#include "MoveHistory.h"

using namespace std;

class GameState {
public:
    string saveID;
    time_t timestamp;
    string playerUsername;
    
    int playerX;
    int playerY;
    int playerDX;
    int playerDY;
    int playerScore;
    int playerLives;
    int playerPowerUps;
    int consecutiveBonusCount;
    
    TileList capturedTiles;
    
    TileList currentTrail;
    
    int tilesCaptured;
    float gameTimer;
    
    int enemyX[5];
    int enemyY[5];
    int enemyDX[5];
    int enemyDY[5];
    
    bool isMultiplayer;
    string player2Username;
    int player2X;
    int player2Y;
    int player2DX;
    int player2DY;
    int player2Score;
    int player2Lives;
    int player2PowerUps;
    
    // Undo/Redo system
    MoveHistory moveHistory;

public:
    GameState();
    
    void generateSaveID();
    
    bool saveToFile(string filename);
    bool loadFromFile(string filename);
    
    void captureBoardState(int grid[Board::M][Board::N]);
    void restoreBoardState(int grid[Board::M][Board::N]);
    
    // Move history methods
    MoveSnapshot captureCurrentState();
    void restoreSnapshot(const MoveSnapshot& snapshot);
    void saveCurrentMove();
    bool undoMove();
    bool redoMove();
    bool canUndo() const;
    bool canRedo() const;
};

#endif
