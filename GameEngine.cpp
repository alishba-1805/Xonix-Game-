/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "GameEngine.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Initialize game engine - setup windows, audio, fonts, and initial game state
GameEngine::GameEngine() 
        : window(nullptr), infoWindow(nullptr), p1(nullptr), p2(nullptr), 
            isMultiplayer(false), inGame(true), tilesCaptured(0), gameOver(false), gameWon(false),
    enemiesFrozen(false), freezeTimer(0.0f), gameTimer(0.0f), spawnProtectionTimer(1.0f),
            p2Frozen(false), p2FreezeTimer(0.0f), showWinnerScreen(false), 
            winnerName(""), winner1Score(0), winner2Score(0), difficultyLevel(1), spaceHeld(false),
            endGameMenuActive(false), endMenuSelection(0), isNewHighScore(false), previousHighScore(0) {
    
    // Initialize input state arrays
    for (int i = 0; i < 256; i++) {
        gameKeyPressed[i] = false;
        gameKeyJustPressed[i] = false;
        keyRepeatTimer[i] = 0.0f;
    }
    
    // Create main game window and separate info panel window with HD support
    window = new sf::RenderWindow(sf::VideoMode({static_cast<unsigned int>(Board::N * Board::TS), 
                                                  static_cast<unsigned int>(Board::M * Board::TS)}), 
                                   "Xonix Game");
    window->setFramerateLimit(60);
    window->setVerticalSyncEnabled(true);
    window->setPosition(sf::Vector2i(100, 100));
    
    infoWindow = new sf::RenderWindow(sf::VideoMode({300u, static_cast<unsigned int>(Board::M * Board::TS)}), 
                                      "Player Info");
    infoWindow->setFramerateLimit(60);
    infoWindow->setPosition(sf::Vector2i(100 + Board::N * Board::TS + 10, 100));
    
    // Initialize audio system (music and sound effects)
    gameMusic = new sf::Music();
    captureSound = nullptr;
    collisionSound = nullptr;
    powerupSound = nullptr;
    gameBackgroundSprite = nullptr;
    
    if (gameMusic->openFromFile("sounds/game_music.ogg")) {
        gameMusic->setLooping(true);
        gameMusic->setVolume(40);
        gameMusic->play();
        cout << "Game music loaded!" << endl;
    } else {
        cout << "Warning: Could not load game music" << endl;
    }
    
    if (captureBuffer.loadFromFile("sounds/capture.wav")) {
        captureSound = new sf::Sound(captureBuffer);
        captureSound->setVolume(60);
    }
    
    if (collisionBuffer.loadFromFile("sounds/collision.wav")) {
        collisionSound = new sf::Sound(collisionBuffer);
        collisionSound->setVolume(70);
    }
    
    if (powerupBuffer.loadFromFile("sounds/powerup.wav")) {
        powerupSound = new sf::Sound(powerupBuffer);
        powerupSound->setVolume(50);
    }
    
    if (!enemyTexture.loadFromFile("images/enemy.png")) {
        cout << "Warning: Could not load enemy texture" << endl;
    }
    if (!gameOverTexture.loadFromFile("images/gameover.png")) {
        cout << "Warning: Could not load gameover texture" << endl;
    }
    
    // Try multiple font paths to ensure cross-platform compatibility
    bool fontLoaded = false;
    string fontPaths[4] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "arial.ttf"
    };
    
    for (int i = 0; i < 4; i++) {
        if (font.openFromFile(fontPaths[i])) {
            fontLoaded = true;
            cout << "Font loaded from: " << fontPaths[i] << endl;
            break;
        }
    }
    
    if (!fontLoaded) {
        cout << "Warning: Could not load any font" << endl;
    }
    
    // Initialize game board with boundary walls (LAND tiles on edges)
    board.initialize();
    for (int i = 0; i < Board::M; i++) {
        for (int j = 0; j < Board::N; j++) {
            if (i == 0 || j == 0 || i == Board::M - 1 || j == Board::N - 1) {
                board.setTile(j, i, Board::LAND);
            }
        }
    }
    
    p1 = new Player("Player1", "");
    p1->setX(Board::N * Board::TS / 2);
    p1->setY(Board::M * Board::TS / 2);
    p1->setLives(5);
    p1->setScore(0);
    cout << "Player initialized with " << p1->getLives() << " lives" << endl;
}

GameEngine::~GameEngine() {
    if (p1 && p1->username == "Player1") {
        delete p1;
    }
    if (window) {
        delete window;
    }
    if (infoWindow) {
        delete infoWindow;
    }
    if (gameMusic) {
        delete gameMusic;
    }
    if (captureSound) {
        delete captureSound;
    }
    if (collisionSound) {
        delete collisionSound;
    }
    if (powerupSound) {
        delete powerupSound;
    }
    if (gameBackgroundSprite) {
        delete gameBackgroundSprite;
    }
}

void GameEngine::run() {
    while (window->isOpen() && infoWindow->isOpen()) {
        updateGameInputState();  // Update input state each frame
        handleGameInput();        // Enhanced input handling
        handleInput();            // Legacy input handling
        
        if (inGame) {
            update();
        }
        
        render();
    }
}

void GameEngine::handleInput() {
    while (auto event = window->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window->close();
            infoWindow->close();
        }
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            // End game menu input handling
            if (endGameMenuActive || gameOver || gameWon || showWinnerScreen) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    returnToMainMenu();
                } else if (keyPressed->code == sf::Keyboard::Key::Up) {
                    endMenuSelection = (endMenuSelection - 1 + 3) % 3;
                } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                    endMenuSelection = (endMenuSelection + 1) % 3;
                } else if (keyPressed->code == sf::Keyboard::Key::Enter || keyPressed->code == sf::Keyboard::Key::Space) {
                    switch (endMenuSelection) {
                        case 0: // Restart
                            restartGame();
                            break;
                        case 1: // Main Menu
                            returnToMainMenu();
                            break;
                        case 2: // Exit
                            window->close();
                            infoWindow->close();
                            break;
                    }
                }
            } else {
                // Normal game input
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window->close();
                    infoWindow->close();
                }
            }
            // Event-based Space may miss if window focus differs; continuous check below
        }
    }
    
    while (auto event = infoWindow->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window->close();
            infoWindow->close();
        }
    }
    
    if (inGame && p1) {
        // Continuous Space check with debounce so one activation per press
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            if (!spaceHeld) {
                activateFreezeEnemy();
                spaceHeld = true;
            }
        } else {
            spaceHeld = false;
        }
        if (sf::Keyboard::isKeyPressed(p1->keyUp)) {
            p1->setDY(-6);
            p1->setDX(0);
        } else if (sf::Keyboard::isKeyPressed(p1->keyDown)) {
            p1->setDY(6);
            p1->setDX(0);
        } else if (sf::Keyboard::isKeyPressed(p1->keyLeft)) {
            p1->setDX(-6);
            p1->setDY(0);
        } else if (sf::Keyboard::isKeyPressed(p1->keyRight)) {
            p1->setDX(6);
            p1->setDY(0);
        }
        
        if (isMultiplayer && p2) {
            if (sf::Keyboard::isKeyPressed(p2->keyUp)) {
                p2->setDY(-6);
                p2->setDX(0);
            } else if (sf::Keyboard::isKeyPressed(p2->keyDown)) {
                p2->setDY(6);
                p2->setDX(0);
            } else if (sf::Keyboard::isKeyPressed(p2->keyLeft)) {
                p2->setDX(-6);
                p2->setDY(0);
            } else if (sf::Keyboard::isKeyPressed(p2->keyRight)) {
                p2->setDX(6);
                p2->setDY(0);
            }
        }
    }
}

void GameEngine::updateGameInputState() {
    // Reset just pressed keys
    for (int i = 0; i < 256; i++) {
        gameKeyJustPressed[i] = false;
        keyRepeatTimer[i] -= 0.016f; // Roughly 60 FPS
    }
    
    // Update movement keys with better responsiveness (cast to int)
    if (!gameKeyPressed[(int)sf::Keyboard::Key::Up] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        gameKeyJustPressed[(int)sf::Keyboard::Key::Up] = true;
    }
    if (!gameKeyPressed[(int)sf::Keyboard::Key::Down] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        gameKeyJustPressed[(int)sf::Keyboard::Key::Down] = true;
    }
    if (!gameKeyPressed[(int)sf::Keyboard::Key::Left] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        gameKeyJustPressed[(int)sf::Keyboard::Key::Left] = true;
    }
    if (!gameKeyPressed[(int)sf::Keyboard::Key::Right] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        gameKeyJustPressed[(int)sf::Keyboard::Key::Right] = true;
    }
    if (!gameKeyPressed[(int)sf::Keyboard::Key::Space] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
        gameKeyJustPressed[(int)sf::Keyboard::Key::Space] = true;
    }
    
    for (int i = 0; i < 256; i++) {
        gameKeyPressed[i] = sf::Keyboard::isKeyPressed((sf::Keyboard::Key)i);
    }
}

void GameEngine::handleGameInput() {
    // Enhanced continuous input handling for smooth gameplay
    if (gameKeyPressed[(int)sf::Keyboard::Key::Up]) {
        if (p1) p1->setDY(-5);
    }
    if (gameKeyPressed[(int)sf::Keyboard::Key::Down]) {
        if (p1) p1->setDY(5);
    }
    if (gameKeyPressed[(int)sf::Keyboard::Key::Left]) {
        if (p1) p1->setDX(-5);
    }
    if (gameKeyPressed[(int)sf::Keyboard::Key::Right]) {
        if (p1) p1->setDX(5);
    }
    
    // Handle space key for power-ups
    if (gameKeyJustPressed[(int)sf::Keyboard::Key::Space]) {
        if (p1 && p1->getPowerUps() > 0) {
            // Activate power-up
            p1->usePowerUp();
            activateFreezeEnemy();
        }
    }
    
    // Two player controls
    if (isMultiplayer && p2) {
        if (gameKeyPressed[(int)sf::Keyboard::Key::W]) {
            p2->setDY(-5);
        }
        if (gameKeyPressed[(int)sf::Keyboard::Key::S]) {
            p2->setDY(5);
        }
        if (gameKeyPressed[(int)sf::Keyboard::Key::A]) {
            p2->setDX(-5);
        }
        if (gameKeyPressed[(int)sf::Keyboard::Key::D]) {
            p2->setDX(5);
        }
    }
}

// Main game update loop - handles player movement, territory capture, and enemy AI
void GameEngine::update() {
    if (!p1 || gameOver) return;
    if (gameWon) return; // Stop updates after win
    
    // Update player 1 position
    p1->move();
    int p1GridX = p1->getX() / Board::TS;
    int p1GridY = p1->getY() / Board::TS;
    
    // Clamp player position to board boundaries
    if (p1GridX < 0 || p1GridX >= Board::N || p1GridY < 0 || p1GridY >= Board::M) {
        p1->setX((p1GridX < 0 ? 0 : (p1GridX >= Board::N ? Board::N - 1 : p1GridX)) * Board::TS);
        p1->setY((p1GridY < 0 ? 0 : (p1GridY >= Board::M ? Board::M - 1 : p1GridY)) * Board::TS);
        p1GridX = p1->getX() / Board::TS;
        p1GridY = p1->getY() / Board::TS;
    }
    
    int currentTile = board.getTile(p1GridX, p1GridY);
    
    // Territory capture triggered when player returns to LAND
    if (currentTile == Board::LAND) {
        // Check if player left a trail (was in empty space)
        bool hasTrail = false;
        for (int y = 0; y < Board::M && !hasTrail; y++) {
            for (int x = 0; x < Board::N && !hasTrail; x++) {
                if (board.getTile(x, y) == Board::P1_TRAIL) {
                    hasTrail = true;
                }
            }
        }
        
        if (hasTrail) {
            p1->stop();
            
            // Record enemy positions and tile states before capture
            int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
            int enemyGridX[5];
            int enemyGridY[5];
            bool enemyWasEmpty[5];
            for (int i = 0; i < activeEnemies; i++) {
                enemyGridX[i] = enemies[i].getX() / Board::TS;
                enemyGridY[i] = enemies[i].getY() / Board::TS;
                enemyWasEmpty[i] = (board.getTile(enemyGridX[i], enemyGridY[i]) == Board::EMPTY);
            }

            // Flood-fill from perimeter-adjacent empty cells (outside region)
            for (int x = 0; x < Board::N; x++) {
                if (board.getTile(x, 1) == Board::EMPTY) board.drop(1, x);
                if (board.getTile(x, Board::M - 2) == Board::EMPTY) board.drop(Board::M - 2, x);
            }
            for (int y = 0; y < Board::M; y++) {
                if (board.getTile(1, y) == Board::EMPTY) board.drop(y, 1);
                if (board.getTile(Board::N - 2, y) == Board::EMPTY) board.drop(y, Board::N - 2);
            }
            
            // Convert enclosed area to captured territory (LAND)
            tilesCaptured = 0;
            for (int y = 0; y < Board::M; y++) {
                for (int x = 0; x < Board::N; x++) {
                    int tileBefore = board.getTile(x, y);
                    if (tileBefore == Board::TEMP) {
                        board.setTile(x, y, Board::EMPTY);
                    } else if (tileBefore == Board::EMPTY || tileBefore == Board::P1_TRAIL) {
                        board.setTile(x, y, Board::LAND);
                        tilesCaptured++;
                    }
                }
            }

            // Kill enemies now enclosed (their tile became LAND and was previously EMPTY)
            bool killedThisCapture = false;
            int aliveCount = 0;
            for (int i = 0; i < activeEnemies; i++) {
                if (!enemies[i].isAlive()) continue;
                int finalTile = board.getTile(enemyGridX[i], enemyGridY[i]);
                if (finalTile == Board::LAND && enemyWasEmpty[i]) {
                    enemies[i].kill();
                    cout << "Enemy " << i + 1 << " captured and destroyed!" << endl;
                    killedThisCapture = true;
                }
                if (enemies[i].isAlive()) aliveCount++;
            }
            if (killedThisCapture && aliveCount == 0) {
                gameWon = true;
                previousHighScore = getHighScore();
                p1->setTotalPoints(p1->getTotalPoints() + p1->getScore());
                leaderboard.insert(p1->username, p1->getTotalPoints());
                isNewHighScore = (p1->getScore() > previousHighScore);
                endGameMenuActive = true;
                cout << "All enemies eliminated! You win!" << endl;
                if (isNewHighScore) {
                    cout << "NEW HIGH SCORE: " << p1->getScore() << " (Previous: " << previousHighScore << ")" << endl;
                }
            }
            
            board.clearTrail(Board::P1_TRAIL);
            
            if (tilesCaptured > 0) {
                calculatePoints();
                if (captureSound) captureSound->play();
            }
        } else {
            p1->stop();
        }
    }
    // Mark player's path through empty space as trail
    else if (currentTile == Board::EMPTY) {
        board.setTile(p1GridX, p1GridY, Board::P1_TRAIL);
    }
    
    // Update player 2 in multiplayer mode (unless frozen by power-up)
    if (isMultiplayer && p2 && !p2Frozen) {
        p2->move();
        int p2GridX = p2->getX() / Board::TS;
        int p2GridY = p2->getY() / Board::TS;
        
        if (p2GridX < 0 || p2GridX >= Board::N || p2GridY < 0 || p2GridY >= Board::M) {
            p2->setX((p2GridX < 0 ? 0 : (p2GridX >= Board::N ? Board::N - 1 : p2GridX)) * Board::TS);
            p2->setY((p2GridY < 0 ? 0 : (p2GridY >= Board::M ? Board::M - 1 : p2GridY)) * Board::TS);
            p2GridX = p2->getX() / Board::TS;
            p2GridY = p2->getY() / Board::TS;
        }
        
        int p2CurrentTile = board.getTile(p2GridX, p2GridY);
        
        if (p2CurrentTile == Board::LAND) {
            bool hasTrail = false;
            for (int y = 0; y < Board::M && !hasTrail; y++) {
                for (int x = 0; x < Board::N && !hasTrail; x++) {
                    if (board.getTile(x, y) == Board::P2_TRAIL) {
                        hasTrail = true;
                    }
                }
            }
            
            if (hasTrail) {
                p2->stop();
                
                int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
                int enemyGridX[5];
                int enemyGridY[5];
                bool enemyWasEmpty[5];
                for (int i = 0; i < activeEnemies; i++) {
                    enemyGridX[i] = enemies[i].getX() / Board::TS;
                    enemyGridY[i] = enemies[i].getY() / Board::TS;
                    enemyWasEmpty[i] = (board.getTile(enemyGridX[i], enemyGridY[i]) == Board::EMPTY);
                }
                // Flood-fill from perimeter-adjacent empty cells (outside region)
                for (int x = 0; x < Board::N; x++) {
                    if (board.getTile(x, 1) == Board::EMPTY) board.drop(1, x);
                    if (board.getTile(x, Board::M - 2) == Board::EMPTY) board.drop(Board::M - 2, x);
                }
                for (int y = 0; y < Board::M; y++) {
                    if (board.getTile(1, y) == Board::EMPTY) board.drop(y, 1);
                    if (board.getTile(Board::N - 2, y) == Board::EMPTY) board.drop(y, Board::N - 2);
                }
                
                int p2TilesCaptured = 0;
                for (int y = 0; y < Board::M; y++) {
                    for (int x = 0; x < Board::N; x++) {
                        int tileBefore = board.getTile(x, y);
                        if (tileBefore == Board::TEMP) {
                            board.setTile(x, y, Board::EMPTY);
                        } else if (tileBefore == Board::EMPTY || tileBefore == Board::P2_TRAIL) {
                            board.setTile(x, y, Board::LAND);
                            p2TilesCaptured++;
                        }
                    }
                }
                bool killedThisCapture = false;
                int aliveCount = 0;
                for (int i = 0; i < activeEnemies; i++) {
                    if (!enemies[i].isAlive()) continue;
                    int finalTile = board.getTile(enemyGridX[i], enemyGridY[i]);
                    if (finalTile == Board::LAND && enemyWasEmpty[i]) {
                        enemies[i].kill();
                        cout << "Enemy " << i + 1 << " captured and destroyed (P2)!" << endl;
                        killedThisCapture = true;
                    }
                    if (enemies[i].isAlive()) aliveCount++;
                }
                if (!isMultiplayer && killedThisCapture && aliveCount == 0) {
                    gameWon = true;
                    previousHighScore = getHighScore();
                    p1->setTotalPoints(p1->getTotalPoints() + p1->getScore());
                    leaderboard.insert(p1->username, p1->getTotalPoints());
                    isNewHighScore = (p1->getScore() > previousHighScore);
                    endGameMenuActive = true;
                    cout << "All enemies eliminated! You win!" << endl;
                    if (isNewHighScore) {
                        cout << "NEW HIGH SCORE: " << p1->getScore() << " (Previous: " << previousHighScore << ")" << endl;
                    }
                }
                board.clearTrail(Board::P2_TRAIL);
                
                if (p2TilesCaptured > 0) {
                    p2->setScore(p2->getScore() + p2TilesCaptured);
                }
            } else {
                p2->stop();
            }
        }
        else if (p2CurrentTile == Board::EMPTY) {
            board.setTile(p2GridX, p2GridY, Board::P2_TRAIL);
        }
    }
    
    gameTimer += 1.0f / 60.0f;
    if (spawnProtectionTimer > 0.0f) {
        spawnProtectionTimer -= 1.0f / 60.0f;
        if (spawnProtectionTimer < 0.0f) spawnProtectionTimer = 0.0f;
    }
    
    if (enemiesFrozen) {
        freezeTimer -= 1.0f / 60.0f;
        if (freezeTimer <= 0.0f) {
            enemiesFrozen = false;
            freezeTimer = 0.0f;
            cout << "Enemies unfrozen!" << endl;
        }
    }
    
    if (p2Frozen) {
        p2FreezeTimer -= 1.0f / 60.0f;
        if (p2FreezeTimer <= 0.0f) {
            p2Frozen = false;
            p2FreezeTimer = 0.0f;
            cout << "Player 2 unfrozen!" << endl;
        }
    }
    
    if (!enemiesFrozen) {
        int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
        for (int i = 0; i < activeEnemies; i++) {
            if (enemies[i].isAlive()) enemies[i].move(board);
        }
    }
    
    if (isMultiplayer) {
        checkMultiplayerCollisions();
    }
    checkCollisions();
}

// Check for player-vs-player collisions in multiplayer mode
// Implements 4 collision rules: both on trail, trail intersection, direct collision, safe on land
void GameEngine::checkMultiplayerCollisions() {
    if (!p1 || !p2) return;
    
    int p1GridX = p1->getX() / Board::TS;
    int p1GridY = p1->getY() / Board::TS;
    int p2GridX = p2->getX() / Board::TS;
    int p2GridY = p2->getY() / Board::TS;
    
    int p1Tile = board.getTile(p1GridX, p1GridY);
    int p2Tile = board.getTile(p2GridX, p2GridY);
    
    bool p1OnTrail = (p1Tile == Board::P1_TRAIL);
    bool p2OnTrail = (p2Tile == Board::P2_TRAIL);
    bool collision = (p1GridX == p2GridX && p1GridY == p2GridY);
    
    // Rule 1: Both players collide while building trails - both lose life
    if (collision && p1OnTrail && p2OnTrail) {
        cout << "Both players died! Collision while both constructing." << endl;
        p1->setLives(p1->getLives() - 1);
        p2->setLives(p2->getLives() - 1);
        
        if (p1->getLives() <= 0 && p2->getLives() <= 0) {
            gameOver = true;
            determineWinner();
            return;
        }
        
        p1->setX(Board::N * Board::TS / 4);
        p1->setY(Board::M * Board::TS / 2);
        p2->setX(3 * Board::N * Board::TS / 4);
        p2->setY(Board::M * Board::TS / 2);
        board.clearTrail(Board::P1_TRAIL);
        board.clearTrail(Board::P2_TRAIL);
        return;
    }
    
    // Rule 2: Player 1 touches Player 2's trail - Player 1 dies
    if (p1Tile == Board::P2_TRAIL) {
        cout << "Player 1 died! Touched Player 2's trail." << endl;
        p1->setLives(p1->getLives() - 1);
        
        if (p1->getLives() <= 0) {
            gameOver = true;
            determineWinner();
            return;
        }
        
        p1->setX(Board::N * Board::TS / 4);
        p1->setY(Board::M * Board::TS / 2);
        board.clearTrail(Board::P1_TRAIL);
        return;
    }
    
    if (p2Tile == Board::P1_TRAIL) {
        cout << "Player 2 died! Touched Player 1's trail." << endl;
        p2->setLives(p2->getLives() - 1);
        
        if (p2->getLives() <= 0) {
            gameOver = true;
            determineWinner();
            return;
        }
        
        p2->setX(3 * Board::N * Board::TS / 4);
        p2->setY(Board::M * Board::TS / 2);
        board.clearTrail(Board::P2_TRAIL);
        return;
    }
    
    if (collision) {
        if (p1OnTrail && !p2OnTrail) {
            cout << "Player 1 died! Collided while constructing." << endl;
            p1->setLives(p1->getLives() - 1);
            
            if (p1->getLives() <= 0) {
                gameOver = true;
                determineWinner();
                return;
            }
            
            p1->setX(Board::N * Board::TS / 4);
            p1->setY(Board::M * Board::TS / 2);
            board.clearTrail(Board::P1_TRAIL);
        } else if (p2OnTrail && !p1OnTrail) {
            cout << "Player 2 died! Collided while constructing." << endl;
            p2->setLives(p2->getLives() - 1);
            
            if (p2->getLives() <= 0) {
                gameOver = true;
                determineWinner();
                return;
            }
            
            p2->setX(3 * Board::N * Board::TS / 4);
            p2->setY(Board::M * Board::TS / 2);
            board.clearTrail(Board::P2_TRAIL);
        }
    }
}
// Display match results and determine winner based on score comparison
void GameEngine::determineWinner() {
    if (!p1 || !p2) return;
    
    cout << "\n=======================================" << endl;
    cout << "          MATCH RESULTS" << endl;
    cout << "=======================================" << endl;
    cout << "Player 1 (" << p1->username << "):" << endl;
    cout << "  Score: " << p1->getScore() << " points" << endl;
    cout << "  Lives: " << p1->getLives() << endl;
    cout << endl;
    cout << "Player 2 (" << p2->username << "):" << endl;
    cout << "  Score: " << p2->getScore() << " points" << endl;
    cout << "  Lives: " << p2->getLives() << endl;
    cout << "=======================================" << endl;
    
    showWinnerScreen = true;
    winner1Score = p1->getScore();
    winner2Score = p2->getScore();
    
    if (p1->getScore() > p2->getScore()) {
        cout << "      WINNER: " << p1->username << "!" << endl;
        winnerName = p1->username;
        p1->recordWin();
        p2->recordLoss();
    } else if (p2->getScore() > p1->getScore()) {
        cout << "      WINNER: " << p2->username << "!" << endl;
        winnerName = p2->username;
        p2->recordWin();
        p1->recordLoss();
    } else {
        cout << "         IT'S A TIE!" << endl;
        winnerName = "TIE";
        p1->recordLoss();
        p2->recordLoss();
    }
    cout << "=======================================" << endl;
    
    p1->setTotalPoints(p1->getTotalPoints() + p1->getScore());
    p2->setTotalPoints(p2->getTotalPoints() + p2->getScore());
    
    // Add scores to leaderboard
    leaderboard.insert(p1->username, p1->getTotalPoints());
    leaderboard.insert(p2->username, p2->getTotalPoints());
    
    endGameMenuActive = true;
}

void GameEngine::checkCollisions() {
    if (!p1) return;
    
    int p1GridX = p1->getX() / Board::TS;
    int p1GridY = p1->getY() / Board::TS;
    
    if (isMultiplayer && board.getTile(p1GridX, p1GridY) == Board::P2_TRAIL) {
        p1->setLives(p1->getLives() - 1);
        if (p1->getLives() <= 0) {
            gameOver = true;
            determineWinner();
            return;
        }
        p1->setX(Board::N * Board::TS / 2);
        p1->setY(Board::M * Board::TS / 2);
        board.clearTrail(Board::P1_TRAIL);
    }
    
    if (spawnProtectionTimer > 0.0f) {
        // Skip enemy collisions during spawn protection
        return;
    }
    // If enemies are frozen, skip enemy collision checks
    if (enemiesFrozen) {
        return;
    }
    int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
    for (int i = 0; i < activeEnemies; i++) {
        if (!enemies[i].isAlive()) continue;
        int enemyGridX = enemies[i].getX() / Board::TS;
        int enemyGridY = enemies[i].getY() / Board::TS;
        
        if (enemyGridX == p1GridX && enemyGridY == p1GridY) {
            p1->setLives(p1->getLives() - 1);
            if (collisionSound) collisionSound->play();
            cout << "Player 1 - Hit by enemy! Lives remaining: " << p1->getLives() << endl;
            
            if (p1->getLives() <= 0) {
                gameOver = true;
                if (!isMultiplayer) {
                    previousHighScore = getHighScore();
                    p1->setTotalPoints(p1->getTotalPoints() + p1->getScore());
                    leaderboard.insert(p1->username, p1->getTotalPoints());
                    isNewHighScore = (p1->getScore() > previousHighScore);
                    endGameMenuActive = true;
                    cout << "Game Over! Total Points: " << p1->getTotalPoints() << endl;
                    if (isNewHighScore) {
                        cout << "NEW HIGH SCORE: " << p1->getScore() << " (Previous: " << previousHighScore << ")" << endl;
                    }
                } else {
                    determineWinner();
                    endGameMenuActive = true;
                }
                return;
            }
            
            p1->setX(Board::N * Board::TS / 2);
            p1->setY(Board::M * Board::TS / 2);
            board.clearTrail(Board::P1_TRAIL);
            spawnProtectionTimer = 1.0f;
            break;
        }
        
        if (board.getTile(enemyGridX, enemyGridY) == Board::P1_TRAIL) {
            p1->setLives(p1->getLives() - 1);
            cout << "Player 1 - Enemy hit trail! Lives remaining: " << p1->getLives() << endl;
            
            if (p1->getLives() <= 0) {
                gameOver = true;
                if (!isMultiplayer) {
                    previousHighScore = getHighScore();
                    p1->setTotalPoints(p1->getTotalPoints() + p1->getScore());
                    leaderboard.insert(p1->username, p1->getTotalPoints());
                    isNewHighScore = (p1->getScore() > previousHighScore);
                    endGameMenuActive = true;
                    cout << "Game Over! Total Points: " << p1->getTotalPoints() << endl;
                    if (isNewHighScore) {
                        cout << "NEW HIGH SCORE: " << p1->getScore() << " (Previous: " << previousHighScore << ")" << endl;
                    }
                } else {
                    determineWinner();
                    endGameMenuActive = true;
                }
                return;
            }
            
            p1->setX(Board::N * Board::TS / 2);
            p1->setY(Board::M * Board::TS / 2);
            board.clearTrail(Board::P1_TRAIL);
            spawnProtectionTimer = 1.0f;
            break;
        }
    }
    
    if (isMultiplayer && p2) {
        int p2GridX = p2->getX() / Board::TS;
        int p2GridY = p2->getY() / Board::TS;
        
        int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
        for (int i = 0; i < activeEnemies; i++) {
            int enemyGridX = enemies[i].getX() / Board::TS;
            int enemyGridY = enemies[i].getY() / Board::TS;
            
            if (enemyGridX == p2GridX && enemyGridY == p2GridY) {
                p2->setLives(p2->getLives() - 1);
                if (collisionSound) collisionSound->play();
                cout << "Player 2 - Hit by enemy! Lives remaining: " << p2->getLives() << endl;
                
                if (p2->getLives() <= 0) {
                    gameOver = true;
                    determineWinner();
                    return;
                }
                
                p2->setX(3 * Board::N * Board::TS / 4);
                p2->setY(Board::M * Board::TS / 2);
                board.clearTrail(Board::P2_TRAIL);
                break;
            }
            
            if (board.getTile(enemyGridX, enemyGridY) == Board::P2_TRAIL) {
                p2->setLives(p2->getLives() - 1);
                cout << "Player 2 - Enemy hit trail! Lives remaining: " << p2->getLives() << endl;
                
                if (p2->getLives() <= 0) {
                    gameOver = true;
                    determineWinner();
                    return;
                }
                
                p2->setX(3 * Board::N * Board::TS / 4);
                p2->setY(Board::M * Board::TS / 2);
                board.clearTrail(Board::P2_TRAIL);
                break;
            }
        }
    }
}

// Calculate points with progressive bonus multipliers based on capture size
// Multipliers: x2 after 3 bonuses (5+ tiles), x4 after 5 bonuses (5+ tiles)
void GameEngine::calculatePoints() {
    if (!p1) return;
    
    int basePoints = tilesCaptured; // 1 point per tile captured
    int bonusCount = p1->getConsecutiveBonusCount();
    int multiplier = 1;
    
    int threshold = 10;
    
    if (bonusCount >= 5) {
        threshold = 5;
        multiplier = 4;
    } else if (bonusCount >= 3) {
        threshold = 5;
        multiplier = 2;
    } else {
        threshold = 10;
        multiplier = 2;
    }
    
    if (tilesCaptured > threshold) {
        basePoints = tilesCaptured * multiplier;
        p1->setConsecutiveBonusCount(bonusCount + 1);
        cout << "BONUS! " << tilesCaptured << " tiles captured = " << basePoints 
                  << " points (x" << multiplier << ")! Bonus count: " << (bonusCount + 1) << endl;
    }
    
    p1->setScore(p1->getScore() + basePoints);
    
    checkPowerUpRewards();
}

// Award freeze power-ups at score milestones: 50, 70, 100, 130, then every 30 points
void GameEngine::checkPowerUpRewards() {
    if (!p1) return;
    
    int score = p1->getScore();
    int lastScore = p1->lastPowerUpScore;
    
    int nextMilestone = 0;
    
    // Check fixed milestones: 50, 70, 100, 130
    if (lastScore < 50 && score >= 50) {
        nextMilestone = 50;
    } else if (lastScore < 70 && score >= 70) {
        nextMilestone = 70;
    } else if (lastScore < 100 && score >= 100) {
        nextMilestone = 100;
    } else if (lastScore < 130 && score >= 130) {
        nextMilestone = 130;
    } else if (score >= 130) {
        // After 130, award power-up every 30 points (160, 190, 220, ...)
        int nextTarget = ((lastScore / 30) + 1) * 30;
        if (nextTarget < 160) nextTarget = 160;
        if (score >= nextTarget) {
            nextMilestone = nextTarget;
        }
    }
    
    if (nextMilestone > 0) {
        p1->addPowerUp();
        p1->lastPowerUpScore = nextMilestone;
        cout << "Player 1 - POWER-UP EARNED at score " << nextMilestone << "! Total power-ups: " 
                  << p1->getPowerUps() << endl;
        if (powerupSound) powerupSound->play();
    }
    
    if (isMultiplayer && p2) {
        int p2Score = p2->getScore();
        int p2LastScore = p2->lastPowerUpScore;
        int p2NextMilestone = 0;
        
        if (p2LastScore < 50 && p2Score >= 50) {
            p2NextMilestone = 50;
        } else if (p2LastScore < 70 && p2Score >= 70) {
            p2NextMilestone = 70;
        } else if (p2LastScore < 100 && p2Score >= 100) {
            p2NextMilestone = 100;
        } else if (p2LastScore < 130 && p2Score >= 130) {
            p2NextMilestone = 130;
        } else if (p2Score >= 130) {
            int nextTarget = ((p2LastScore / 30) + 1) * 30;
            if (nextTarget < 160) nextTarget = 160;
            if (p2Score >= nextTarget) {
                p2NextMilestone = nextTarget;
            }
        }
        
        if (p2NextMilestone > 0) {
            p2->addPowerUp();
            p2->lastPowerUpScore = p2NextMilestone;
            cout << "Player 2 - POWER-UP EARNED at score " << p2NextMilestone << "! Total power-ups: " 
                      << p2->getPowerUps() << endl;
            if (powerupSound) powerupSound->play();
        }
    }
}

void GameEngine::activateFreezeEnemy() {
    if (!p1) return;
    
    if (p1->usePowerUp()) {
        enemiesFrozen = true;
        // Harder levels reduce freeze duration slightly
        float baseFreeze = 3.0f;
        float penalty = 0.3f * (difficultyLevel - 1);
        freezeTimer = baseFreeze - penalty;
        if (freezeTimer < 1.5f) freezeTimer = 1.5f;
        if (powerupSound) powerupSound->play();
        cout << "Freeze power-up activated. Duration: " << freezeTimer << "s. Remaining: " << p1->getPowerUps() << endl;
        
        if (isMultiplayer && p2) {
            p2Frozen = true;
            p2FreezeTimer = 3.0f;
        }
        
        cout << "FREEZE ACTIVATED! Enemies" 
                  << (isMultiplayer ? " and other player" : "") 
                  << " frozen for 3 seconds. Remaining power-ups: " 
                  << p1->getPowerUps() << endl;
    } else {
        cout << "No power-ups available!" << endl;
    }
}

void GameEngine::render() {
    window->clear(sf::Color::Black);
    
    if (inGame) {
        sf::RectangleShape tile(sf::Vector2f(Board::TS - 1, Board::TS - 1));
        
        for (int y = 0; y < Board::M; y++) {
            for (int x = 0; x < Board::N; x++) {
                tile.setPosition(sf::Vector2f(static_cast<float>(x * Board::TS), static_cast<float>(y * Board::TS)));
                
                int tileType = board.getTile(x, y);
                switch (tileType) {
                    case Board::EMPTY:
                        tile.setFillColor(sf::Color::Black);
                        break;
                    case Board::LAND:
                        tile.setFillColor(sf::Color::Green);
                        break;
                    case Board::P1_TRAIL:
                        tile.setFillColor(sf::Color::Blue);
                        break;
                    case Board::P2_TRAIL:
                        tile.setFillColor(sf::Color::Red);
                        break;
                    case Board::TEMP:
                        tile.setFillColor(sf::Color::Yellow);
                        break;
                }
                
                window->draw(tile);
            }
        }
        
        sf::Sprite enemySprite(enemyTexture);
        enemySprite.setOrigin(sf::Vector2f(enemyTexture.getSize().x / 2.f, enemyTexture.getSize().y / 2.f));
        
        if (enemiesFrozen) {
            enemySprite.setColor(sf::Color(100, 100, 255, 255));
        } else {
            enemySprite.setColor(sf::Color::White);
        }
        
        int activeEnemies = difficultyLevel <= 1 ? 2 : (difficultyLevel == 2 ? 3 : (difficultyLevel == 3 ? 4 : 5));
        for (int i = 0; i < activeEnemies; i++) {
            if (!enemies[i].isAlive()) continue;
            enemySprite.setPosition(sf::Vector2f(
                static_cast<float>(enemies[i].getX() + Board::TS / 2), 
                static_cast<float>(enemies[i].getY() + Board::TS / 2)
            ));
            enemySprite.setRotation(sf::degrees(enemies[i].getRotation()));
            window->draw(enemySprite);
        }
        
        if (p1) {
            sf::CircleShape p1Shape(Board::TS / 2 - 2);
            p1Shape.setPosition(sf::Vector2f(static_cast<float>(p1->getX()) + 2, static_cast<float>(p1->getY()) + 2));
            p1Shape.setFillColor(p1->getThemeColor());
            window->draw(p1Shape);
        }
        
        if (isMultiplayer && p2) {
            sf::CircleShape p2Shape(Board::TS / 2 - 2);
            p2Shape.setPosition(sf::Vector2f(static_cast<float>(p2->getX()) + 2, static_cast<float>(p2->getY()) + 2));
            p2Shape.setFillColor(sf::Color::Magenta);
            window->draw(p2Shape);
        }
        
        infoWindow->clear(sf::Color(20, 20, 30));
        
        int minutes = (int)gameTimer / 60;
        int seconds = (int)gameTimer % 60;
        sf::Text timerText(font, "Time: " + to_string(minutes) + ":" + 
                          (seconds < 10 ? "0" : "") + to_string(seconds), 20);
        timerText.setPosition(sf::Vector2f(85.f, 10.f));
        timerText.setFillColor(sf::Color::White);
        infoWindow->draw(timerText);
        
        if (p1) {
            float xOffset = isMultiplayer ? 10.f : 10.f;
            float panelWidth = isMultiplayer ? 135.f : 280.f;
            
            sf::Text titleText(font, isMultiplayer ? "P1" : "PLAYER INFO", isMultiplayer ? 20 : 24);
            titleText.setPosition(sf::Vector2f(isMultiplayer ? 40.f : 70.f, isMultiplayer ? 45.f : 20.f));
            titleText.setFillColor(sf::Color::Cyan);
            titleText.setStyle(sf::Text::Bold);
            infoWindow->draw(titleText);
            
            sf::RectangleShape separator(sf::Vector2f(panelWidth, 2.f));
            separator.setPosition(sf::Vector2f(xOffset, isMultiplayer ? 75.f : 60.f));
            separator.setFillColor(sf::Color::Cyan);
            infoWindow->draw(separator);
            
            float yPos = isMultiplayer ? 85.f : 80.f;
            int fontSize = isMultiplayer ? 14 : 18;
            int valueSize = isMultiplayer ? 16 : 20;
            
            if (!isMultiplayer) {
                sf::Text playerLabel(font, "Player:", fontSize);
                playerLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
                playerLabel.setFillColor(sf::Color(150, 150, 150));
                infoWindow->draw(playerLabel);
                
                sf::Text playerText(font, p1->username, valueSize);
                playerText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + 30.f));
                playerText.setFillColor(sf::Color::Cyan);
                playerText.setStyle(sf::Text::Bold);
                infoWindow->draw(playerText);
                yPos += 80.f;
            } else {
                sf::Text playerText(font, p1->username, 14);
                playerText.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
                playerText.setFillColor(sf::Color::Cyan);
                infoWindow->draw(playerText);
                yPos += 25.f;
            }
            
            sf::Text livesLabel(font, "Lives:", fontSize);
            livesLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            livesLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(livesLabel);
            
            sf::Text livesText(font, to_string(p1->getLives()), isMultiplayer ? 22 : 28);
            livesText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + (isMultiplayer ? 20.f : 30.f)));
            livesText.setFillColor(sf::Color::Red);
            livesText.setStyle(sf::Text::Bold);
            infoWindow->draw(livesText);
            yPos += isMultiplayer ? 55.f : 80.f;
            
            sf::Text scoreLabel(font, "Score:", fontSize);
            scoreLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            scoreLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(scoreLabel);
            
            sf::Text scoreText(font, to_string(p1->getScore()), isMultiplayer ? 20 : 28);
            scoreText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + (isMultiplayer ? 20.f : 30.f)));
            scoreText.setFillColor(sf::Color::Yellow);
            scoreText.setStyle(sf::Text::Bold);
            infoWindow->draw(scoreText);
            yPos += isMultiplayer ? 55.f : 80.f;
            
            sf::Text powerUpLabel(font, "Power-Ups:", fontSize);
            powerUpLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            powerUpLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(powerUpLabel);
            
            string powerUpStr = to_string(p1->getPowerUps());
            if (!isMultiplayer) powerUpStr += " (SPACE)";
            sf::Text powerUpText(font, powerUpStr, valueSize);
            powerUpText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + (isMultiplayer ? 20.f : 30.f)));
            powerUpText.setFillColor(sf::Color::Cyan);
            powerUpText.setStyle(sf::Text::Bold);
            infoWindow->draw(powerUpText);
        }
        
        if (isMultiplayer && p2) {
            float xOffset = 155.f;
            float yPos = 45.f;
            
            sf::Text titleText(font, "P2", 20);
            titleText.setPosition(sf::Vector2f(195.f, yPos));
            titleText.setFillColor(sf::Color::Magenta);
            titleText.setStyle(sf::Text::Bold);
            infoWindow->draw(titleText);
            
            sf::RectangleShape separator(sf::Vector2f(135.f, 2.f));
            separator.setPosition(sf::Vector2f(xOffset, 75.f));
            separator.setFillColor(sf::Color::Magenta);
            infoWindow->draw(separator);
            
            yPos = 85.f;
            
            sf::Text playerText(font, p2->username, 14);
            playerText.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            playerText.setFillColor(sf::Color::Magenta);
            infoWindow->draw(playerText);
            yPos += 25.f;
            
            sf::Text livesLabel(font, "Lives:", 14);
            livesLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            livesLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(livesLabel);
            
            sf::Text livesText(font, to_string(p2->getLives()), 22);
            livesText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + 20.f));
            livesText.setFillColor(sf::Color::Red);
            livesText.setStyle(sf::Text::Bold);
            infoWindow->draw(livesText);
            yPos += 55.f;
            
            sf::Text scoreLabel(font, "Score:", 14);
            scoreLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            scoreLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(scoreLabel);
            
            sf::Text scoreText(font, to_string(p2->getScore()), 20);
            scoreText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + 20.f));
            scoreText.setFillColor(sf::Color::Yellow);
            scoreText.setStyle(sf::Text::Bold);
            infoWindow->draw(scoreText);
            yPos += 55.f;
            
            sf::Text powerUpLabel(font, "Power-Ups:", 14);
            powerUpLabel.setPosition(sf::Vector2f(xOffset + 10.f, yPos));
            powerUpLabel.setFillColor(sf::Color(150, 150, 150));
            infoWindow->draw(powerUpLabel);
            
            sf::Text powerUpText(font, to_string(p2->getPowerUps()), 16);
            powerUpText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + 20.f));
            powerUpText.setFillColor(sf::Color::Cyan);
            powerUpText.setStyle(sf::Text::Bold);
            infoWindow->draw(powerUpText);
            
            if (p2Frozen) {
                sf::Text frozenText(font, "FROZEN!", 16);
                frozenText.setPosition(sf::Vector2f(xOffset + 10.f, yPos + 50.f));
                frozenText.setFillColor(sf::Color::Blue);
                frozenText.setStyle(sf::Text::Bold);
                infoWindow->draw(frozenText);
            }
        }
        
        if (enemiesFrozen || p2Frozen) {
            float yPos = isMultiplayer ? 310.f : 480.f;
            sf::Text freezeLabel(font, "FREEZE ACTIVE!", isMultiplayer ? 16 : 20);
            freezeLabel.setPosition(sf::Vector2f(isMultiplayer ? 85.f : 20.f, yPos));
            freezeLabel.setFillColor(sf::Color::Blue);
            freezeLabel.setStyle(sf::Text::Bold);
            infoWindow->draw(freezeLabel);
            
            sf::Text freezeTimerText(font, to_string((int)(freezeTimer + 1)) + "s", isMultiplayer ? 14 : 16);
            freezeTimerText.setPosition(sf::Vector2f(isMultiplayer ? 110.f : 20.f, yPos + 25.f));
            freezeTimerText.setFillColor(sf::Color::White);
            infoWindow->draw(freezeTimerText);
        }
        
        infoWindow->display();
        
        if (isMultiplayer && showWinnerScreen) {
            sf::RectangleShape overlay(sf::Vector2f(window->getSize().x, window->getSize().y));
            overlay.setFillColor(sf::Color(0, 0, 0, 200));
            window->draw(overlay);
            
            float boxWidth = 500.f;
            float boxHeight = 350.f;
            float boxX = (window->getSize().x - boxWidth) / 2;
            float boxY = (window->getSize().y - boxHeight) / 2;
            
            sf::RectangleShape resultBox(sf::Vector2f(boxWidth, boxHeight));
            resultBox.setPosition(sf::Vector2f(boxX, boxY));
            resultBox.setFillColor(sf::Color(30, 30, 60));
            resultBox.setOutlineColor(sf::Color(255, 215, 0));
            resultBox.setOutlineThickness(5.f);
            window->draw(resultBox);
            
            sf::Text titleText(font, "MATCH RESULTS", 40);
            titleText.setPosition(sf::Vector2f(boxX + 120.f, boxY + 20.f));
            titleText.setFillColor(sf::Color(255, 215, 0));
            titleText.setStyle(sf::Text::Bold);
            window->draw(titleText);
            
            sf::Text p1NameText(font, p1->username, 28);
            p1NameText.setPosition(sf::Vector2f(boxX + 50.f, boxY + 90.f));
            p1NameText.setFillColor(sf::Color::Cyan);
            p1NameText.setStyle(sf::Text::Bold);
            window->draw(p1NameText);
            
            sf::Text p1ScoreText(font, "Score: " + to_string(winner1Score), 24);
            p1ScoreText.setPosition(sf::Vector2f(boxX + 50.f, boxY + 130.f));
            p1ScoreText.setFillColor(sf::Color::White);
            window->draw(p1ScoreText);
            
            sf::Text vsText(font, "VS", 30);
            vsText.setPosition(sf::Vector2f(boxX + boxWidth/2 - 25.f, boxY + 105.f));
            vsText.setFillColor(sf::Color(200, 200, 200));
            vsText.setStyle(sf::Text::Bold);
            window->draw(vsText);
            
            sf::Text p2NameText(font, p2->username, 28);
            p2NameText.setPosition(sf::Vector2f(boxX + boxWidth - 200.f, boxY + 90.f));
            p2NameText.setFillColor(sf::Color::Magenta);
            p2NameText.setStyle(sf::Text::Bold);
            window->draw(p2NameText);
            
            sf::Text p2ScoreText(font, "Score: " + to_string(winner2Score), 24);
            p2ScoreText.setPosition(sf::Vector2f(boxX + boxWidth - 200.f, boxY + 130.f));
            p2ScoreText.setFillColor(sf::Color::White);
            window->draw(p2ScoreText);
            
            sf::RectangleShape separator(sf::Vector2f(boxWidth - 40.f, 3.f));
            separator.setPosition(sf::Vector2f(boxX + 20.f, boxY + 180.f));
            separator.setFillColor(sf::Color(255, 215, 0));
            window->draw(separator);
            
            string winnerText;
            sf::Color winnerColor;
            if (winnerName == "TIE") {
                winnerText = "IT'S A TIE!";
                winnerColor = sf::Color(255, 165, 0);
            } else {
                winnerText = "WINNER: " + winnerName + "!";
                winnerColor = sf::Color(255, 215, 0);
            }
            
            sf::Text winnerAnnouncement(font, winnerText, 36);
            float winnerTextWidth = winnerAnnouncement.getLocalBounds().size.x;
            winnerAnnouncement.setPosition(sf::Vector2f(boxX + (boxWidth - winnerTextWidth)/2, boxY + 210.f));
            winnerAnnouncement.setFillColor(winnerColor);
            winnerAnnouncement.setStyle(sf::Text::Bold);
            window->draw(winnerAnnouncement);
            
            showEndGameMenu();
        }
        else if (gameOver || gameWon) {
            showEndGameMenu();
        }
    } else {
        showMenu();
    }
    
    window->display();
}

void GameEngine::startSinglePlayer(Player* player) {
    p1 = player;
    p2 = nullptr;
    isMultiplayer = false;
    inGame = true;
    gameWon = false;
    // Revive enemies for new session
    for (int i = 0; i < 5; i++) {
        enemies[i].revive();
    }
    
    p1->setX(Board::N * Board::TS / 2);
    p1->setY(Board::M * Board::TS / 2);
    
    board.initialize();
    // Create a LAND border so captures have a boundary
    for (int i = 0; i < Board::M; i++) {
        for (int j = 0; j < Board::N; j++) {
            if (i == 0 || j == 0 || i == Board::M - 1 || j == Board::N - 1) {
                board.setTile(j, i, Board::LAND);
            }
        }
    }
    // Randomize and set enemy speeds/positions
    float speedScale = 0.8f + 0.3f * (difficultyLevel - 1);
    if (speedScale < 0.5f) speedScale = 0.5f;
    for (int i = 0; i < 5; i++) {
        enemies[i].setX((rand() % (Board::N - 4) + 2) * Board::TS);
        enemies[i].setY((rand() % (Board::M - 4) + 2) * Board::TS);
        int base = 3;
        int dx = (rand() % 2 == 0 ? 1 : -1) * (int)(base * speedScale);
        int dy = (rand() % 2 == 0 ? 1 : -1) * (int)(base * speedScale);
        if (dx == 0) dx = (rand() % 2 == 0 ? 1 : -1);
        if (dy == 0) dy = (rand() % 2 == 0 ? 1 : -1);
        enemies[i].setDX(dx);
        enemies[i].setDY(dy);
    }
}

void GameEngine::startMultiplayer(Player* player1, Player* player2) {
    p1 = player1;
    p2 = player2;
    isMultiplayer = true;
    inGame = true;
    gameOver = false;
    gameWon = false;
    tilesCaptured = 0;
    showWinnerScreen = false;
    winnerName = "";
    winner1Score = 0;
    winner2Score = 0;
    
    p1->setLives(5);
    p1->setScore(0);
    p2->setLives(5);
    p2->setScore(0);
    
    p1->setControls(sf::Keyboard::Key::Up, sf::Keyboard::Key::Down, 
                    sf::Keyboard::Key::Left, sf::Keyboard::Key::Right);
    p2->setControls(sf::Keyboard::Key::W, sf::Keyboard::Key::S, 
                    sf::Keyboard::Key::A, sf::Keyboard::Key::D);
    
    p1->setX(Board::N * Board::TS / 4);
    p1->setY(Board::M * Board::TS / 2);
    p1->setDX(0);
    p1->setDY(0);
    
    p2->setX(3 * Board::N * Board::TS / 4);
    p2->setY(Board::M * Board::TS / 2);
    p2->setDX(0);
    p2->setDY(0);
    
    board.initialize();
    for (int i = 0; i < Board::M; i++) {
        for (int j = 0; j < Board::N; j++) {
            if (i == 0 || j == 0 || i == Board::M - 1 || j == Board::N - 1) {
                board.setTile(j, i, Board::LAND);
            }
        }
    }
    
    float speedScale = 0.8f + 0.3f * (difficultyLevel - 1);
    if (speedScale < 0.5f) speedScale = 0.5f;
    for (int i = 0; i < 5; i++) {
        enemies[i].setX((rand() % (Board::N - 4) + 2) * Board::TS);
        enemies[i].setY((rand() % (Board::M - 4) + 2) * Board::TS);
        int base = 3;
        int dx = (rand() % 2 == 0 ? 1 : -1) * (int)(base * speedScale);
        int dy = (rand() % 2 == 0 ? 1 : -1) * (int)(base * speedScale);
        if (dx == 0) dx = (rand() % 2 == 0 ? 1 : -1);
        if (dy == 0) dy = (rand() % 2 == 0 ? 1 : -1);
        enemies[i].setDX(dx);
        enemies[i].setDY(dy);
        enemies[i].revive();
    }
    
    cout << "Multiplayer game initialized!" << endl;
    cout << "Player 1: " << p1->username << " (Arrow Keys)" << endl;
    cout << "Player 2: " << p2->username << " (WASD)" << endl;
}

void GameEngine::showMenu() {
    sf::Text title(font, "XONIX GAME", 50);
    title.setPosition(sf::Vector2f(static_cast<float>(Board::N * Board::TS / 2 - 150), 100.f));
    title.setFillColor(sf::Color::White);
    window->draw(title);
    
    sf::Text start(font, "1. Start Game", 30);
    start.setPosition(sf::Vector2f(static_cast<float>(Board::N * Board::TS / 2 - 100), 200.f));
    start.setFillColor(sf::Color::White);
    window->draw(start);
    
    sf::Text multi(font, "2. Multiplayer", 30);
    multi.setPosition(sf::Vector2f(static_cast<float>(Board::N * Board::TS / 2 - 100), 250.f));
    multi.setFillColor(sf::Color::White);
    window->draw(multi);
    
    sf::Text leader(font, "3. Leaderboard", 30);
    leader.setPosition(sf::Vector2f(static_cast<float>(Board::N * Board::TS / 2 - 100), 300.f));
    leader.setFillColor(sf::Color::White);
    window->draw(leader);
}

void GameEngine::showLeaderboard() {
    ScoreEntry* scores = leaderboard.getSortedArray();
    int count = leaderboard.size();
    
    for (int i = 0; i < count; i++) {
        sf::Text entry(font, scores[i].username + ": " + to_string(scores[i].score), 25);
        entry.setPosition(sf::Vector2f(100.f, static_cast<float>(100 + i * 40)));
        entry.setFillColor(sf::Color::White);
        window->draw(entry);
    }
    
    delete[] scores;
}

void GameEngine::showInventory() {
}

string GameEngine::saveGame() {
    if (!p1) return "";
    
    GameState state;
    
    state.generateSaveID();
    state.playerUsername = p1->username;
    
    state.playerX = p1->getX();
    state.playerY = p1->getY();
    state.playerDX = p1->getDX();
    state.playerDY = p1->getDY();
    state.playerScore = p1->getScore();
    state.playerLives = p1->getLives();
    state.playerPowerUps = p1->getPowerUps();
    state.consecutiveBonusCount = p1->getConsecutiveBonusCount();
    
    state.tilesCaptured = tilesCaptured;
    state.gameTimer = gameTimer;
    
    for (int i = 0; i < 5; i++) {
        state.enemyX[i] = enemies[i].getX();
        state.enemyY[i] = enemies[i].getY();
        state.enemyDX[i] = enemies[i].getDX();
        state.enemyDY[i] = enemies[i].getDY();
    }
    
    state.isMultiplayer = isMultiplayer;
    if (isMultiplayer && p2) {
        state.player2Username = p2->username;
        state.player2X = p2->getX();
        state.player2Y = p2->getY();
        state.player2DX = p2->getDX();
        state.player2DY = p2->getDY();
        state.player2Score = p2->getScore();
        state.player2Lives = p2->getLives();
        state.player2PowerUps = p2->getPowerUps();
    }
    
    state.captureBoardState(board.getGrid());
    
    string filename = "saves/" + state.saveID + ".sav";
    if (state.saveToFile(filename)) {
        return state.saveID;
    }
    
    return "";
}

bool GameEngine::loadGame(string saveID) {
    if (saveID.empty()) return false;
    
    GameState state;
    
    string filename = "saves/" + saveID + ".sav";
    if (!state.loadFromFile(filename)) {
        return false;
    }
    
    if (p1) {
        p1->setX(state.playerX);
        p1->setY(state.playerY);
        p1->setDX(state.playerDX);
        p1->setDY(state.playerDY);
        p1->setScore(state.playerScore);
        p1->setLives(state.playerLives);
        p1->setPowerUps(state.playerPowerUps);
        p1->setConsecutiveBonusCount(state.consecutiveBonusCount);
    }
    
    tilesCaptured = state.tilesCaptured;
    gameTimer = state.gameTimer;
    
    for (int i = 0; i < 5; i++) {
        enemies[i].setX(state.enemyX[i]);
        enemies[i].setY(state.enemyY[i]);
        enemies[i].setDX(state.enemyDX[i]);
        enemies[i].setDY(state.enemyDY[i]);
    }
    
    isMultiplayer = state.isMultiplayer;
    if (isMultiplayer && p2) {
        p2->setX(state.player2X);
        p2->setY(state.player2Y);
        p2->setDX(state.player2DX);
        p2->setDY(state.player2DY);
        p2->setScore(state.player2Score);
        p2->setLives(state.player2Lives);
        p2->setPowerUps(state.player2PowerUps);
    }
    
    state.restoreBoardState(board.getGrid());
    
    return true;
}

// Get current high score from leaderboard
int GameEngine::getHighScore() {
    ScoreEntry* scores = leaderboard.getSortedArray();
    int count = leaderboard.size();
    int highScore = 0;
    
    if (count > 0) {
        highScore = scores[0].score;
    }
    
    delete[] scores;
    return highScore;
}

// Render end game menu with options and final score
void GameEngine::showEndGameMenu() {
    // Dark overlay
    sf::RectangleShape overlay(sf::Vector2f(window->getSize().x, window->getSize().y));
    overlay.setFillColor(sf::Color(0, 0, 0, 220));
    window->draw(overlay);
    
    float boxWidth = 480.f;
    float boxHeight = 380.f;
    float boxX = (window->getSize().x - boxWidth) / 2;
    float boxY = (window->getSize().y - boxHeight) / 2;
    if (boxY < 10.f) boxY = 10.f;
    
    // Main menu box
    sf::RectangleShape menuBox(sf::Vector2f(boxWidth, boxHeight));
    menuBox.setPosition(sf::Vector2f(boxX, boxY));
    menuBox.setFillColor(sf::Color(25, 25, 45));
    menuBox.setOutlineColor(isNewHighScore ? sf::Color(255, 215, 0) : sf::Color(100, 150, 255));
    menuBox.setOutlineThickness(4.f);
    window->draw(menuBox);
    
    // Title based on game state
    string titleText;
    sf::Color titleColor;
    if (showWinnerScreen && isMultiplayer) {
        if (winnerName == "TIE") {
            titleText = "IT'S A TIE!";
            titleColor = sf::Color(255, 165, 0);
        } else {
            titleText = winnerName + " WINS!";
            titleColor = sf::Color(255, 215, 0);
        }
    } else if (gameWon) {
        titleText = "VICTORY!";
        titleColor = sf::Color(0, 255, 100);
    } else {
        titleText = "GAME OVER";
        titleColor = sf::Color(255, 100, 100);
    }
    
    sf::Text title(font, titleText, 36);
    title.setFillColor(titleColor);
    title.setStyle(sf::Text::Bold);
    float titleWidth = title.getLocalBounds().size.x;
    title.setPosition(sf::Vector2f(boxX + (boxWidth - titleWidth) / 2, boxY + 20.f));
    window->draw(title);
    
    // Separator line
    sf::RectangleShape separator(sf::Vector2f(boxWidth - 40.f, 2.f));
    separator.setPosition(sf::Vector2f(boxX + 20.f, boxY + 70.f));
    separator.setFillColor(sf::Color(100, 150, 255));
    window->draw(separator);
    
    // Display scores
    float yOffset = boxY + 90.f;
    
    if (isMultiplayer && p1 && p2) {
        // Multiplayer scores
        sf::Text p1Label(font, p1->username + ":", 26);
        p1Label.setPosition(sf::Vector2f(boxX + 80.f, yOffset));
        p1Label.setFillColor(sf::Color::Cyan);
        window->draw(p1Label);
        
        sf::Text p1ScoreText(font, to_string(winner1Score) + " pts", 28);
        p1ScoreText.setFillColor(sf::Color::Yellow);
        p1ScoreText.setStyle(sf::Text::Bold);
        p1ScoreText.setPosition(sf::Vector2f(boxX + boxWidth - 180.f, yOffset));
        window->draw(p1ScoreText);
        
        yOffset += 50.f;
        
        sf::Text p2Label(font, p2->username + ":", 26);
        p2Label.setPosition(sf::Vector2f(boxX + 80.f, yOffset));
        p2Label.setFillColor(sf::Color::Magenta);
        window->draw(p2Label);
        
        sf::Text p2ScoreText(font, to_string(winner2Score) + " pts", 28);
        p2ScoreText.setFillColor(sf::Color::Yellow);
        p2ScoreText.setStyle(sf::Text::Bold);
        p2ScoreText.setPosition(sf::Vector2f(boxX + boxWidth - 180.f, yOffset));
        window->draw(p2ScoreText);
        
        yOffset += 60.f;
    } else if (p1) {
        // Single player score
        sf::Text scoreLabel(font, "Final Score:", 22);
        scoreLabel.setPosition(sf::Vector2f(boxX + 60.f, yOffset));
        scoreLabel.setFillColor(sf::Color(180, 180, 180));
        window->draw(scoreLabel);
        
        sf::Text scoreValue(font, to_string(p1->getScore()), 36);
        scoreValue.setFillColor(sf::Color::Yellow);
        scoreValue.setStyle(sf::Text::Bold);
        float scoreWidth = scoreValue.getLocalBounds().size.x;
        scoreValue.setPosition(sf::Vector2f(boxX + (boxWidth - scoreWidth) / 2, yOffset + 30.f));
        window->draw(scoreValue);
        
        yOffset += 85.f;
        
        // High score indicator
        if (isNewHighScore) {
            sf::Text newHighScoreText(font, "NEW HIGH SCORE!", 24);
            newHighScoreText.setFillColor(sf::Color(255, 215, 0));
            newHighScoreText.setStyle(sf::Text::Bold);
            float hsWidth = newHighScoreText.getLocalBounds().size.x;
            newHighScoreText.setPosition(sf::Vector2f(boxX + (boxWidth - hsWidth) / 2, yOffset));
            window->draw(newHighScoreText);
            
            // Animated glow effect for high score
            sf::CircleShape glow(60.f);
            glow.setFillColor(sf::Color(255, 215, 0, 30));
            glow.setPosition(sf::Vector2f(boxX + (boxWidth - 120.f) / 2, yOffset - 8.f));
            window->draw(glow);
            
            yOffset += 40.f;
        } else {
            sf::Text highScoreText(font, "High Score: " + to_string(previousHighScore), 18);
            highScoreText.setFillColor(sf::Color(150, 150, 150));
            float hsWidth = highScoreText.getLocalBounds().size.x;
            highScoreText.setPosition(sf::Vector2f(boxX + (boxWidth - hsWidth) / 2, yOffset));
            window->draw(highScoreText);
            
            yOffset += 40.f;
        }
    }
    
    // Menu options separator
    sf::RectangleShape separator2(sf::Vector2f(boxWidth - 40.f, 2.f));
    separator2.setPosition(sf::Vector2f(boxX + 20.f, yOffset + 8.f));
    separator2.setFillColor(sf::Color(100, 150, 255));
    window->draw(separator2);
    
    yOffset += 30.f;
    
    // Menu options
    string options[3] = {"Restart Game", "Main Menu", "Exit Game"};
    sf::Color optionColors[3] = {sf::Color(100, 255, 100), sf::Color(100, 200, 255), sf::Color(255, 100, 100)};
    
    for (int i = 0; i < 3; i++) {
        bool selected = (i == endMenuSelection);
        
        // Selection highlight box
        if (selected) {
            sf::RectangleShape highlight(sf::Vector2f(boxWidth - 80.f, 40.f));
            highlight.setPosition(sf::Vector2f(boxX + 40.f, yOffset + i * 48.f - 4.f));
            highlight.setFillColor(sf::Color(50, 80, 150, 100));
            highlight.setOutlineColor(sf::Color(100, 150, 255));
            highlight.setOutlineThickness(2.f);
            window->draw(highlight);
        }
        
        sf::Text optionText(font, options[i], 22);
        optionText.setPosition(sf::Vector2f(boxX + 80.f, yOffset + i * 48.f));
        optionText.setFillColor(selected ? sf::Color::White : optionColors[i]);
        if (selected) {
            optionText.setStyle(sf::Text::Bold);
        }
        window->draw(optionText);
        
        // Arrow indicator for selected option
        if (selected) {
            sf::Text arrow(font, ">", 26);
            arrow.setPosition(sf::Vector2f(boxX + 50.f, yOffset + i * 48.f - 3.f));
            arrow.setFillColor(sf::Color::White);
            arrow.setStyle(sf::Text::Bold);
            window->draw(arrow);
        }
    }
    
    // Controls hint
    sf::Text controls(font, "UP/DOWN to select, ENTER to confirm", 14);
    controls.setFillColor(sf::Color(150, 150, 150));
    float controlsWidth = controls.getLocalBounds().size.x;
    controls.setPosition(sf::Vector2f(boxX + (boxWidth - controlsWidth) / 2, boxY + boxHeight - 30.f));
    window->draw(controls);
}

// Restart the current game mode with same settings
void GameEngine::restartGame() {
    endGameMenuActive = false;
    gameOver = false;
    gameWon = false;
    showWinnerScreen = false;
    isNewHighScore = false;
    endMenuSelection = 0;
    
    if (isMultiplayer && p1 && p2) {
        startMultiplayer(p1, p2);
    } else if (p1) {
        startSinglePlayer(p1);
    }
}

// Return to main menu (close game windows)
void GameEngine::returnToMainMenu() {
    window->close();
    infoWindow->close();
}
