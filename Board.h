/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef BOARD_H
#define BOARD_H

class Board {
public:
    static const int M = 25;
    static const int N = 40;
    static const int TS = 18;
    
    static const int EMPTY = 0;
    static const int LAND = 1;
    static const int P1_TRAIL = 2;
    static const int P2_TRAIL = 3;
    static const int TEMP = -1;

private:
    int grid[M][N];

public:
    Board();
    
    void drop(int y, int x);
    void setTile(int x, int y, int type);
    int getTile(int x, int y);
    void clearTrail(int trailType);
    void fillTerritory();
    
    void initialize();
    
    int (*getGrid())[N] { 
        return grid;
     }
};

#endif
