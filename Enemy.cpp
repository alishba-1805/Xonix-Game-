/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "Enemy.h"
#include <cstdlib>
#include <ctime>

Enemy::Enemy() {
    static bool seeded = false;
    if (!seeded) {
        srand(static_cast<unsigned int>(time(0)));
        seeded = true;
    }
    
    x = (rand() % (Board::N - 2) + 1) * Board::TS;
    y = (rand() % (Board::M - 2) + 1) * Board::TS;
    dx = (rand() % 2 == 0) ? -3 : 3;
    dy = (rand() % 2 == 0) ? -3 : 3;
    alive = true;
    rotation = 0.0f;
}

void Enemy::move(Board& board) {
    if (!alive) return;
    
    // Calculate rotation speed based on movement velocity
    // Faster movement = faster rotation
    float speed = abs(dx) + abs(dy);
    rotation += speed * 2.0f;  // Rotate 2 degrees per pixel of movement
    
    // Keep rotation in 0-360 range
    if (rotation >= 360.0f) {
        rotation -= 360.0f;
    }
    
    x += dx;
    int gridX = x / Board::TS;
    int gridY = y / Board::TS;
    
    if (board.getTile(gridX, gridY) == Board::LAND) {
        dx = -dx;
        x += dx;
    }
    
    y += dy;
    gridX = x / Board::TS;
    gridY = y / Board::TS;
    
    if (board.getTile(gridX, gridY) == Board::LAND) {
        dy = -dy;
        y += dy;
    }
}
