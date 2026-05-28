/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Board.h"
#include "Player.h"
#include "Enemy.h"
#include "ScoreHeap.h"
#include "ThemeTree.h"
#include "MatchQueue.h"
#include "GameState.h"
#include <string>

using namespace std;

class GameEngine {
private:
    sf::RenderWindow* window;
    sf::RenderWindow* infoWindow;
    Board board;
    
    // Enhanced input handling for professional gameplay
    bool gameKeyPressed[256];      // Track currently pressed keys
    bool gameKeyJustPressed[256];  // Track newly pressed keys this frame
    float keyRepeatTimer[256];     // For continuous key presses
    Player* p1;
    Player* p2;
    Enemy enemies[5];
    
    sf::Music* gameMusic;
    sf::SoundBuffer captureBuffer;
    sf::SoundBuffer collisionBuffer;
    sf::SoundBuffer powerupBuffer;
    sf::Sound* captureSound;
    sf::Sound* collisionSound;
    sf::Sound* powerupSound;
    
    sf::Texture gameBackgroundTexture;
    sf::Sprite* gameBackgroundSprite;
    
    ScoreHeap leaderboard;
    ThemeTree inventory;
    MatchQueue matchQueue;
    
    bool isMultiplayer;
    bool inGame;
    
    int tilesCaptured;
    bool gameOver;
    bool gameWon;
    bool enemiesFrozen;
    float freezeTimer;
    float gameTimer;
    float spawnProtectionTimer;
    bool spaceHeld;
    bool p2Frozen;
    float p2FreezeTimer;
    bool showWinnerScreen;
    string winnerName;
    int winner1Score;
    int winner2Score;
    int difficultyLevel;
    
    // End game menu system
    bool endGameMenuActive;
    int endMenuSelection; // 0=Restart, 1=Main Menu, 2=Exit
    bool isNewHighScore;
    int previousHighScore;
    
    sf::Texture emptyTexture;
    sf::Texture landTexture;
    sf::Texture trailTexture;
    sf::Texture playerTexture;
    sf::Texture enemyTexture;
    sf::Texture gameOverTexture;
    sf::Font font;

public:
    GameEngine();
    
    ~GameEngine();
    
    void run();
    
    void update();
    void render();
    void handleInput();
    void checkCollisions();
    void calculatePoints();
    
    void startSinglePlayer(Player* player);
    void startMultiplayer(Player* player1, Player* player2);
    
    void showMenu();
    void showLeaderboard();
    void showInventory();
    void handleGameInput();         // New: Enhanced game input
    void updateGameInputState();    // New: Update input states each frame
    
    string saveGame();
    bool loadGame(string saveID);
    
    void checkPowerUpRewards();
    void activateFreezeEnemy();
    void checkMultiplayerCollisions();
    void determineWinner();
    void showEndGameMenu();
    void restartGame();
    void returnToMainMenu();
    int getHighScore();
    
    void setPlayer1(Player* player) { p1 = player; }
    void setPlayer2(Player* player) { p2 = player; }
    void setMultiplayer(bool multiplayer) { isMultiplayer = multiplayer; }
    void setDifficultyLevel(int lvl) { difficultyLevel = lvl; }
};

#endif
