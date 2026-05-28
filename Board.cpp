/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "Board.h"

Board::Board() {
    initialize();
}

// Initialize game board - set all tiles to EMPTY state
void Board::initialize() {
    for (int y = 0; y < M; y++) {
        for (int x = 0; x < N; x++) {
            grid[y][x] = EMPTY;
        }
    }
}

// Recursive flood-fill algorithm to mark connected empty tiles as TEMP
// Used for territory capture - marks areas containing enemies vs captured areas
void Board::drop(int y, int x) {
    // Boundary check - stop recursion if out of bounds
    if (y < 0 || y >= M || x < 0 || x >= N) {
        return;
    }
    
    // Mark empty tile as temporary, stop if already marked or occupied
    if (grid[y][x] == EMPTY) {
        grid[y][x] = TEMP;
    } else {
        return;
    }
    
    // Recursively flood-fill in all 4 directions (up, down, left, right)
    if (y - 1 >= 0 && grid[y - 1][x] == EMPTY) drop(y - 1, x);
    if (y + 1 < M && grid[y + 1][x] == EMPTY) drop(y + 1, x);
    if (x - 1 >= 0 && grid[y][x - 1] == EMPTY) drop(y, x - 1);
    if (x + 1 < N && grid[y][x + 1] == EMPTY) drop(y, x + 1);
}

void Board::setTile(int x, int y, int type) {
    if (x >= 0 && x < N && y >= 0 && y < M) {
        grid[y][x] = type;
    }
}

int Board::getTile(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < M) {
        return grid[y][x];
    }
    return -999;
}

// Remove all trail tiles of specified type (P1_TRAIL or P2_TRAIL)
void Board::clearTrail(int trailType) {
    for (int y = 0; y < M; y++) {
        for (int x = 0; x < N; x++) {
            if (grid[y][x] == trailType) {
                grid[y][x] = EMPTY;
            }
        }
    }
}

// Convert all TEMP tiles to LAND (captured territory)
void Board::fillTerritory() {
    for (int y = 0; y < M; y++) {
        for (int x = 0; x < N; x++) {
            if (grid[y][x] == TEMP) {
                grid[y][x] = LAND;
            }
        }
    }
}
