/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "GameState.h"
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

GameState::GameState() 
    : timestamp(0), playerX(0), playerY(0), playerDX(0), playerDY(0),
      playerScore(0), playerLives(3), playerPowerUps(0), consecutiveBonusCount(0),
      tilesCaptured(0), gameTimer(0.0f), isMultiplayer(false),
      player2X(0), player2Y(0), player2DX(0), player2DY(0),
      player2Score(0), player2Lives(3), player2PowerUps(0) {
    
    for (int i = 0; i < 5; i++) {
        enemyX[i] = 0;
        enemyY[i] = 0;
        enemyDX[i] = 0;
        enemyDY[i] = 0;
    }
}

void GameState::generateSaveID() {
    time(&timestamp);
    saveID = playerUsername + "_" + to_string(timestamp);
}

void GameState::captureBoardState(int grid[Board::M][Board::N]) {
    for (int y = 0; y < Board::M; y++) {
        capturedTiles.clear();
        currentTrail.clear();
        for (int x = 0; x < Board::N; x++) {
            if (grid[y][x] == Board::LAND) {
                capturedTiles.add(x, y);
            } else if (grid[y][x] == Board::P1_TRAIL || grid[y][x] == Board::P2_TRAIL) {
                currentTrail.add(x, y);
            }
        }
    }
}

void GameState::restoreBoardState(int grid[Board::M][Board::N]) {
    for (int y = 0; y < Board::M; y++) {
        for (int x = 0; x < Board::N; x++) {
            if (y == 0 || y == Board::M - 1 || x == 0 || x == Board::N - 1) {
                grid[y][x] = Board::LAND;
            } else {
                grid[y][x] = Board::EMPTY;
            }
        }
    }
    
    PointNode* current = capturedTiles.getHead();
    while (current != nullptr) {
        if (current->x >= 0 && current->x < Board::N && 
            current->y >= 0 && current->y < Board::M) {
            grid[current->y][current->x] = Board::LAND;
        }
        current = current->next;
    }
    
    current = currentTrail.getHead();
    while (current != nullptr) {
        if (current->x >= 0 && current->x < Board::N && 
            current->y >= 0 && current->y < Board::M) {
            grid[current->y][current->x] = Board::P1_TRAIL;
        }
        current = current->next;
    }
}

bool GameState::saveToFile(string filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open save file: " << filename << endl;
        return false;
    }
    
    file << saveID << endl;
    file << timestamp << endl;
    file << playerUsername << endl;
    
    file << playerX << " " << playerY << " " << playerDX << " " << playerDY << endl;
    file << playerScore << " " << playerLives << " " << playerPowerUps << " " << consecutiveBonusCount << endl;
    file << tilesCaptured << " " << gameTimer << endl;
    
    for (int i = 0; i < 5; i++) {
        file << enemyX[i] << " " << enemyY[i] << " " << enemyDX[i] << " " << enemyDY[i] << endl;
    }
    
    file << isMultiplayer << endl;
    if (isMultiplayer) {
        file << player2Username << endl;
        file << player2X << " " << player2Y << " " << player2DX << " " << player2DY << endl;
        file << player2Score << " " << player2Lives << " " << player2PowerUps << endl;
    }
    
    file << "CAPTURED_TILES" << endl;
    PointNode* current = capturedTiles.getHead();
    while (current != nullptr) {
        file << current->x << " " << current->y << endl;
        current = current->next;
    }
    file << "END_CAPTURED" << endl;
    
    file << "CURRENT_TRAIL" << endl;
    current = currentTrail.getHead();
    while (current != nullptr) {
        file << current->x << " " << current->y << endl;
        current = current->next;
    }
    file << "END_TRAIL" << endl;
    
    file.close();
    
    cout << "\n=== GAME SAVED ===" << endl;
    cout << "Save ID: " << saveID << endl;
    cout << "Timestamp: " << ctime(&timestamp);
    cout << "Player: " << playerUsername << endl;
    cout << "Score: " << playerScore << endl;
    cout << "==================" << endl;
    
    return true;
}

bool GameState::loadFromFile(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open save file: " << filename << endl;
        return false;
    }
    
    string line;
    
    getline(file, saveID);
    file >> timestamp;
    file.ignore();
    getline(file, playerUsername);
    
    file >> playerX >> playerY >> playerDX >> playerDY;
    file >> playerScore >> playerLives >> playerPowerUps >> consecutiveBonusCount;
    
    file >> tilesCaptured >> gameTimer;
    
    for (int i = 0; i < 5; i++) {
        file >> enemyX[i] >> enemyY[i] >> enemyDX[i] >> enemyDY[i];
    }
    
    file >> isMultiplayer;
    file.ignore();
    if (isMultiplayer) {
        getline(file, player2Username);
        file >> player2X >> player2Y >> player2DX >> player2DY;
        file >> player2Score >> player2Lives >> player2PowerUps;
        file.ignore();
    }
    
    getline(file, line);
    capturedTiles.clear();
    while (getline(file, line)) {
        if (line == "END_CAPTURED") break;
        size_t sp = line.find(' ');
        if (sp != string::npos) {
            int x = stoi(line.substr(0, sp));
            int y = stoi(line.substr(sp + 1));
            capturedTiles.add(x, y);
        }
    }
    
    getline(file, line);
    currentTrail.clear();
    while (getline(file, line)) {
        if (line == "END_TRAIL") break;
        size_t sp = line.find(' ');
        if (sp != string::npos) {
            int x = stoi(line.substr(0, sp));
            int y = stoi(line.substr(sp + 1));
            currentTrail.add(x, y);
        }
    }
    
    file.close();
    
    cout << "\n=== GAME LOADED ===" << endl;
    cout << "Save ID: " << saveID << endl;
    cout << "Timestamp: " << ctime(&timestamp);
    cout << "Player: " << playerUsername << endl;
    cout << "Score: " << playerScore << endl;
    cout << "===================" << endl;
    
    return true;
}

// ===== MOVE HISTORY METHODS =====

MoveSnapshot GameState::captureCurrentState() {
    MoveSnapshot snapshot;
    
    snapshot.playerX = playerX;
    snapshot.playerY = playerY;
    snapshot.playerDX = playerDX;
    snapshot.playerDY = playerDY;
    snapshot.playerScore = playerScore;
    snapshot.playerLives = playerLives;
    
    // Deep copy tiles
    PointNode* current = capturedTiles.getHead();
    while (current) {
        snapshot.capturedTiles.add(current->x, current->y);
        current = current->next;
    }
    
    current = currentTrail.getHead();
    while (current) {
        snapshot.trail.add(current->x, current->y);
        current = current->next;
    }
    
    for (int i = 0; i < 5; i++) {
        snapshot.enemyPositions[i][0] = enemyX[i];
        snapshot.enemyPositions[i][1] = enemyY[i];
        snapshot.enemyDirections[i][0] = enemyDX[i];
        snapshot.enemyDirections[i][1] = enemyDY[i];
    }
    
    return snapshot;
}

void GameState::restoreSnapshot(const MoveSnapshot& snapshot) {
    playerX = snapshot.playerX;
    playerY = snapshot.playerY;
    playerDX = snapshot.playerDX;
    playerDY = snapshot.playerDY;
    playerScore = snapshot.playerScore;
    playerLives = snapshot.playerLives;
    
    capturedTiles.clear();
    PointNode* current = snapshot.capturedTiles.getHead();
    while (current) {
        capturedTiles.add(current->x, current->y);
        current = current->next;
    }
    
    currentTrail.clear();
    current = snapshot.trail.getHead();
    while (current) {
        currentTrail.add(current->x, current->y);
        current = current->next;
    }
    
    for (int i = 0; i < 5; i++) {
        enemyX[i] = snapshot.enemyPositions[i][0];
        enemyY[i] = snapshot.enemyPositions[i][1];
        enemyDX[i] = snapshot.enemyDirections[i][0];
        enemyDY[i] = snapshot.enemyDirections[i][1];
    }
}

void GameState::saveCurrentMove() {
    MoveSnapshot snapshot = captureCurrentState();
    moveHistory.pushState(snapshot);
}

bool GameState::undoMove() {
    MoveSnapshot* previous = moveHistory.undo();
    if (previous) {
        restoreSnapshot(*previous);
        return true;
    }
    return false;
}

bool GameState::redoMove() {
    MoveSnapshot* next = moveHistory.redo();
    if (next) {
        restoreSnapshot(*next);
        return true;
    }
    return false;
}

bool GameState::canUndo() const {
    return moveHistory.canUndo();
}

bool GameState::canRedo() const {
    return moveHistory.canRedo();
}
