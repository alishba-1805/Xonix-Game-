/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include "Auth.h"
#include "GameEngine.h"
#include "MatchQueue.h"
#include "ThemeTree.h"

using namespace std;

class MenuManager {
private:
    sf::RenderWindow* window;
    sf::Font font;
    sf::Font titleFont;
    
    // Enhanced input system for better key handling
    bool keyPressed[256];      // Track currently pressed keys
    bool keyJustPressed[256];  // Track newly pressed keys this frame
    
    // HD Resolution constants
    static const unsigned int SCREEN_WIDTH = 1920;
    static const unsigned int SCREEN_HEIGHT = 1080;
    
    sf::Music* backgroundMusic;
    sf::SoundBuffer clickBuffer;
    sf::SoundBuffer hoverBuffer;
    sf::Sound* clickSound;
    sf::Sound* hoverSound;
    
    sf::Texture backgroundTexture;
    sf::Sprite* backgroundSprite;
    sf::Texture particleTexture;
    float animationTime;
    
    struct Particle {
        float x, y;
        float vx, vy;
        float lifetime;
        sf::Color color;
    };
    Particle particles[100];
    int particleCount;
    AuthManager* authManager;
    GameEngine* gameEngine;
    
    static const int MAIN_MENU = 0;
    static const int LOGIN = 1;
    static const int REGISTER = 2;
    static const int GAME_MENU = 3;
    static const int PROFILE = 4;
    static const int FRIENDS = 5;
    static const int LEADERBOARD = 6;
    static const int INVENTORY = 7;
    static const int MATCHMAKING = 8;
    static const int PLAYING = 9;
    static const int SAVE_GAME = 10;
    static const int LOAD_GAME = 11;
    static const int LEVEL_SELECT = 12;
    
    int currentScreen;
    Player* currentPlayer;
    
    MatchQueue matchQueue;
    bool inMatchQueue;
    Player* matchedOpponent;
    float matchSearchTime;
    
    string inputBuffer;
    string usernameInput;
    string passwordInput;
    bool inputtingUsername;
    
    string friendSearchInput;
    bool searchingFriend;
    
    string saveIDInput;
    string lastSaveID;
    
    ThemeTree themeInventory;
    int selectedThemeID;
    string themeSearchInput;
    bool searchingTheme;

    int selectedLevel; // 1 (Easy) .. 5 (Extreme)
    
public:
    MenuManager(sf::RenderWindow* win, AuthManager* auth);
    ~MenuManager();
    
    void run();
    void handleInput();
    void updateInputState();      // New: Update key states each frame
    void handleTextInput(char c); // New: Handle text character input
    void render();
    void updateParticles(float deltaTime);
    void renderParticles();
    void playClickSound();
    void playHoverSound();
    void drawFuturisticButton(float x, float y, float width, float height, string text, sf::Color color, bool hover = false);
    void drawGlowEffect(float x, float y, float radius, sf::Color color);
    
    void showMainMenu();
    void showLoginScreen();
    void showRegisterScreen();
    void showGameMenu();
    void showProfile();
    void showFriends();
    void showLeaderboard();
    void showInventory();
    void showMatchmaking();
    void showSaveScreen();
    void showLoadScreen();
    void showLevelSelect();
    
    void login();
    void registerUser();
    void logout();
    void startGame();
    void startLocalTwoPlayer();
    void saveGame();
    void loadGame();
    
    void joinMatchmaking();
    void leaveMatchmaking();
    void checkForMatch();
    void startMatchedGame();
    
    void sendFriendRequest(string targetUsername);
    void acceptFriendRequest(string senderUsername);
    void rejectFriendRequest(string senderUsername);
    
    void initializeThemes();
    void selectTheme(int themeID);
    void searchThemeByID();
    void searchThemeByName();
};

#endif
