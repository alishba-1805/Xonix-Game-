/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef ENEMY_H
#define ENEMY_H

#include "Board.h"

class Enemy {
private:
    int x;
    int y;
    int dx;
    int dy;
    bool alive;
    float rotation;  // Rotation angle in degrees

public:
    Enemy();
    
    void move(Board& board);
    
    int getX() const { return x; }
    int getY() const { return y; }
    int getDX() const { return dx; }
    int getDY() const { return dy; }
    bool isAlive() const { return alive; }
    float getRotation() const { return rotation; }
    
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void setDX(int newDX) { dx = newDX; }
    void setDY(int newDY) { dy = newDY; }
    void kill() { alive = false; dx = 0; dy = 0; }
    void revive() { alive = true; }
};

#endif
