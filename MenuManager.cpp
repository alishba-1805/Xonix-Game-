/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "MenuManager.h"
#include <iostream>
#include <fstream>
#include <cmath>

MenuManager::MenuManager(sf::RenderWindow* win, AuthManager* auth) 
    : window(win), authManager(auth), gameEngine(nullptr),
      currentScreen(MAIN_MENU), currentPlayer(nullptr), 
      inputtingUsername(true), inMatchQueue(false), 
      matchedOpponent(nullptr), matchSearchTime(0.0f),
      searchingFriend(false), lastSaveID(""),
    selectedThemeID(1), searchingTheme(false), selectedLevel(1),
      animationTime(0.0f), particleCount(0) {
    
    // Initialize input state arrays
    for (int i = 0; i < 256; i++) {
        keyPressed[i] = false;
        keyJustPressed[i] = false;
    }
    
    bool fontLoaded = false;
    
    if (font.openFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/Arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/consola.ttf")) {
        fontLoaded = true;
    }
    
    if (fontLoaded) {
        cout << "Font loaded successfully!" << endl;
    } else {
        cout << "ERROR: Could not load any font. Text will not display!" << endl;
    }
    
    if (!titleFont.openFromFile("C:/Windows/Fonts/impact.ttf")) {
        titleFont = font;
    }
    
    backgroundSprite = nullptr;
    
    backgroundMusic = new sf::Music();
    clickSound = nullptr;
    hoverSound = nullptr;
    
    if (backgroundMusic->openFromFile("sounds/menu_music.ogg")) {
        backgroundMusic->setLooping(true);
        backgroundMusic->setVolume(30);
        backgroundMusic->play();
        cout << "Background music loaded!" << endl;
    } else {
        cout << "Warning: Could not load background music" << endl;
    }
    
    if (clickBuffer.loadFromFile("sounds/click.wav")) {
        clickSound = new sf::Sound(clickBuffer);
        clickSound->setVolume(50);
    } else {
        cout << "Warning: Could not load click sound" << endl;
    }
    
    if (hoverBuffer.loadFromFile("sounds/hover.wav")) {
        hoverSound = new sf::Sound(hoverBuffer);
        hoverSound->setVolume(30);
    } else {
        cout << "Warning: Could not load hover sound" << endl;
    }
    
    for (int i = 0; i < 100; i++) {
        particles[i].x = rand() % 800;
        particles[i].y = rand() % 600;
        particles[i].vx = (rand() % 100 - 50) / 100.0f;
        particles[i].vy = (rand() % 100 - 50) / 100.0f;
        particles[i].lifetime = 1.0f;
        particles[i].color = sf::Color(100 + rand() % 156, 100 + rand() % 156, 200 + rand() % 56, 200);
    }
    particleCount = 100;
    
    initializeThemes();
}

MenuManager::~MenuManager() {
    if (gameEngine) {
        delete gameEngine;
    }
    if (backgroundMusic) {
        delete backgroundMusic;
    }
    if (clickSound) {
        delete clickSound;
    }
    if (hoverSound) {
        delete hoverSound;
    }
}

void MenuManager::run() {
    while (window->isOpen()) {
        updateInputState();  // Update input state each frame
        handleInput();
        render();
    }
}

void MenuManager::handleInput() {
    while (auto event = window->pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window->close();
            return;
        }
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (currentScreen == LOGIN || currentScreen == REGISTER) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (inputtingUsername && !usernameInput.empty()) {
                        inputtingUsername = false;
                    } else if (!inputtingUsername && !passwordInput.empty()) {
                        if (currentScreen == LOGIN) {
                            login();
                        } else {
                            registerUser();
                        }
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (inputtingUsername && !usernameInput.empty()) {
                        usernameInput.pop_back();
                    } else if (!inputtingUsername && !passwordInput.empty()) {
                        passwordInput.pop_back();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    currentScreen = MAIN_MENU;
                    usernameInput.clear();
                    passwordInput.clear();
                    inputtingUsername = true;
                }
            }
            else if (currentScreen == MAIN_MENU) {
                if (keyPressed->code == sf::Keyboard::Key::Num1) {
                    currentScreen = LOGIN;
                } else if (keyPressed->code == sf::Keyboard::Key::Num2) {
                    currentScreen = REGISTER;
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window->close();
                }
            }
            else if (currentScreen == GAME_MENU) {
                if (keyPressed->code == sf::Keyboard::Key::Num1) {
                    startGame();
                } else if (keyPressed->code == sf::Keyboard::Key::Num2) {
                    currentScreen = PROFILE;
                } else if (keyPressed->code == sf::Keyboard::Key::Num3) {
                    currentScreen = FRIENDS;
                } else if (keyPressed->code == sf::Keyboard::Key::Num4) {
                    currentScreen = LEADERBOARD;
                } else if (keyPressed->code == sf::Keyboard::Key::Num5) {
                    currentScreen = INVENTORY;
                } else if (keyPressed->code == sf::Keyboard::Key::Num6) {
                    currentScreen = MATCHMAKING;
                } else if (keyPressed->code == sf::Keyboard::Key::Num7) {
                    currentScreen = SAVE_GAME;
                } else if (keyPressed->code == sf::Keyboard::Key::Num8) {
                    currentScreen = LOAD_GAME;
                } else if (keyPressed->code == sf::Keyboard::Key::Num9) {
                    startLocalTwoPlayer();
                } else if (keyPressed->code == sf::Keyboard::Key::Num0) {
                    currentScreen = LEVEL_SELECT;
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    logout();
                }
            }
            else if (currentScreen == LEVEL_SELECT) {
                if (keyPressed->code >= sf::Keyboard::Key::Num1 && keyPressed->code <= sf::Keyboard::Key::Num5) {
                    selectedLevel = (int)keyPressed->code - (int)sf::Keyboard::Key::Num0;
                    cout << "Selected Level: " << selectedLevel << endl;
                    startGame();
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == MATCHMAKING) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (!inMatchQueue) {
                        joinMatchmaking();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Space) {
                    if (inMatchQueue) {
                        leaveMatchmaking();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    if (inMatchQueue) {
                        leaveMatchmaking();
                    }
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == FRIENDS) {
                if (keyPressed->code == sf::Keyboard::Key::Tab) {
                    searchingFriend = !searchingFriend;
                    friendSearchInput.clear();
                } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (searchingFriend && !friendSearchInput.empty()) {
                        sendFriendRequest(friendSearchInput);
                        friendSearchInput.clear();
                        searchingFriend = false;
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::A) {
                    string requests = currentPlayer->requests.serialize();
                    if (!requests.empty()) {
                        string firstRequest = "";
                        for (int i = 0; i < requests.length(); i++) {
                            if (requests[i] == ',') break;
                            firstRequest += requests[i];
                        }
                        acceptFriendRequest(firstRequest);
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::R) {
                    string requests = currentPlayer->requests.serialize();
                    if (!requests.empty()) {
                        string firstRequest = "";
                        for (int i = 0; i < requests.length(); i++) {
                            if (requests[i] == ',') break;
                            firstRequest += requests[i];
                        }
                        rejectFriendRequest(firstRequest);
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (searchingFriend && !friendSearchInput.empty()) {
                        friendSearchInput.pop_back();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    searchingFriend = false;
                    friendSearchInput.clear();
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == SAVE_GAME) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    saveGame();
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == LOAD_GAME) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (!saveIDInput.empty()) {
                        loadGame();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (!saveIDInput.empty()) {
                        saveIDInput.pop_back();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    saveIDInput.clear();
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == INVENTORY) {
                // Toggle search mode with S
                if (keyPressed->code == sf::Keyboard::Key::S) {
                    searchingTheme = !searchingTheme;
                    if (!searchingTheme && !themeSearchInput.empty()) {
                        // When exiting search, perform search
                        // Try ID first, then name
                        searchThemeByID();
                        if (themeInventory.search(selectedThemeID) == nullptr) {
                            searchThemeByName();
                        }
                        themeSearchInput.clear();
                    }
                // Direct numeric selection when not in search mode
                } else if (!searchingTheme &&
                           keyPressed->code >= sf::Keyboard::Key::Num0 &&
                           keyPressed->code <= sf::Keyboard::Key::Num9) {
                    int digit = (int)keyPressed->code - (int)sf::Keyboard::Key::Num0;
                    int themeID = (digit == 0) ? 10 : digit;
                    selectTheme(themeID);
                } else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (searchingTheme && !themeSearchInput.empty()) {
                        themeSearchInput.pop_back();
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (!themeSearchInput.empty()) {
                        // Try ID
                        bool didID = false;
                        try { (void)stoi(themeSearchInput); didID = true; } catch (...) { didID = false; }
                        if (didID) searchThemeByID(); else searchThemeByName();
                        themeSearchInput.clear();
                        searchingTheme = false;
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    searchingTheme = false;
                    themeSearchInput.clear();
                    currentScreen = GAME_MENU;
                }
            }
            else if (currentScreen == PROFILE || currentScreen == LEADERBOARD) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    currentScreen = GAME_MENU;
                }
            }
        }
        
        if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
            if (currentScreen == LOGIN || currentScreen == REGISTER) {
                char c = static_cast<char>(textEntered->unicode);
                if (c >= 32 && c < 127 && c != ' ') {
                    if (inputtingUsername) {
                        usernameInput += c;
                    } else {
                        passwordInput += c;
                    }
                }
            }
            else if (currentScreen == FRIENDS && searchingFriend) {
                char c = static_cast<char>(textEntered->unicode);
                if (c >= 32 && c < 127 && c != ' ') {
                    friendSearchInput += c;
                }
            }
            else if (currentScreen == LOAD_GAME) {
                char c = static_cast<char>(textEntered->unicode);
                if (c >= 32 && c < 127 && c != ' ') {
                    saveIDInput += c;
                }
            }
            else if (currentScreen == INVENTORY && searchingTheme) {
                char c = static_cast<char>(textEntered->unicode);
                if ((c >= '0' && c <= '9') ||
                    (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ') {
                    themeSearchInput += c;
                }
            }
        }
    }
}

void MenuManager::updateInputState() {
    // Reset just pressed keys
    for (int i = 0; i < 256; i++) {
        keyJustPressed[i] = false;
    }
    
    // Update key states from SFML's real-time keyboard check (cast to int)
    keyJustPressed[(int)sf::Keyboard::Key::Num1] = !keyPressed[(int)sf::Keyboard::Key::Num1] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1);
    keyJustPressed[(int)sf::Keyboard::Key::Num2] = !keyPressed[(int)sf::Keyboard::Key::Num2] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2);
    keyJustPressed[(int)sf::Keyboard::Key::Num3] = !keyPressed[(int)sf::Keyboard::Key::Num3] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3);
    keyJustPressed[(int)sf::Keyboard::Key::Num4] = !keyPressed[(int)sf::Keyboard::Key::Num4] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4);
    keyJustPressed[(int)sf::Keyboard::Key::Num5] = !keyPressed[(int)sf::Keyboard::Key::Num5] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num5);
    keyJustPressed[(int)sf::Keyboard::Key::Num6] = !keyPressed[(int)sf::Keyboard::Key::Num6] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num6);
    keyJustPressed[(int)sf::Keyboard::Key::Num7] = !keyPressed[(int)sf::Keyboard::Key::Num7] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num7);
    keyJustPressed[(int)sf::Keyboard::Key::Num8] = !keyPressed[(int)sf::Keyboard::Key::Num8] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num8);
    keyJustPressed[(int)sf::Keyboard::Key::Num9] = !keyPressed[(int)sf::Keyboard::Key::Num9] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num9);
    keyJustPressed[(int)sf::Keyboard::Key::Num0] = !keyPressed[(int)sf::Keyboard::Key::Num0] && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num0);
    
    for (int i = 0; i < 256; i++) {
        keyPressed[i] = sf::Keyboard::isKeyPressed((sf::Keyboard::Key)i);
    }
}

void MenuManager::handleTextInput(char c) {
    if (currentScreen == LOGIN || currentScreen == REGISTER) {
        if (inputtingUsername) {
            if (c >= 32 && c <= 126) { // Printable characters
                usernameInput += c;
            }
        } else {
            if (c >= 32 && c <= 126) {
                passwordInput += c;
            }
        }
    }
}

void MenuManager::render() {
    window->clear(sf::Color(10, 10, 25));
    
    // HD-aware background grid
    for (int i = 0; i < SCREEN_HEIGHT; i += 10) {
        sf::RectangleShape gradientLine(sf::Vector2f(SCREEN_WIDTH, 10));
        gradientLine.setPosition(sf::Vector2f(0, i));
        int colorVal = 10 + (int)(5 * sin(animationTime + i * 0.01f));
        gradientLine.setFillColor(sf::Color(colorVal, colorVal, colorVal + 15));
        window->draw(gradientLine);
    }
    
    for (int x = 0; x < SCREEN_WIDTH; x += 40) {
        sf::RectangleShape line(sf::Vector2f(1, SCREEN_HEIGHT));
        line.setPosition(sf::Vector2f(x, 0));
        line.setFillColor(sf::Color(30, 30, 60, 50));
        window->draw(line);
    }
    for (int y = 0; y < SCREEN_HEIGHT; y += 40) {
        sf::RectangleShape line(sf::Vector2f(SCREEN_WIDTH, 1));
        line.setPosition(sf::Vector2f(0, y));
        line.setFillColor(sf::Color(30, 30, 60, 50));
        window->draw(line);
    }
    
    updateParticles(1.0f / 60.0f);
    renderParticles();
    
    switch (currentScreen) {
        case MAIN_MENU:
            showMainMenu();
            break;
        case LOGIN:
            showLoginScreen();
            break;
        case REGISTER:
            showRegisterScreen();
            break;
        case GAME_MENU:
            showGameMenu();
            break;
        case LEVEL_SELECT:
            showLevelSelect();
            break;
        case PROFILE:
            showProfile();
            break;
        case FRIENDS:
            showFriends();
            break;
        case LEADERBOARD:
            showLeaderboard();
            break;
        case INVENTORY:
            showInventory();
            break;
        case MATCHMAKING:
            showMatchmaking();
            break;
        case SAVE_GAME:
            showSaveScreen();
            break;
        case LOAD_GAME:
            showLoadScreen();
            break;
        case PLAYING:
            break;
    }
    
    window->display();
}

void MenuManager::showMainMenu() {
    // Center everything for HD resolution (1920x1080)
    drawGlowEffect(SCREEN_WIDTH/2, 150, 80, sf::Color(255, 255, 0));
    
    sf::Text title(titleFont, "X O N I X", 120);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 280.f, 80.f));
    title.setFillColor(sf::Color(255, 255, 100));
    title.setStyle(sf::Text::Bold);
    title.setOutlineThickness(4.f);
    title.setOutlineColor(sf::Color(200, 200, 0));
    title.setLetterSpacing(2.0f);
    window->draw(title);
    
    sf::Text subtitle(font, "~ The Ultimate Territory Conquest ~", 28);
    subtitle.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 280.f, 220.f));
    subtitle.setFillColor(sf::Color(150, 150, 200));
    subtitle.setStyle(sf::Text::Italic);
    window->draw(subtitle);
    
    // Center buttons
    float buttonX = SCREEN_WIDTH/2 - 175.f;
    float buttonY = 350.f;
    drawFuturisticButton(buttonX, buttonY, 350, 80, "1. LOGIN", sf::Color(0, 255, 255), false);
    drawFuturisticButton(buttonX, buttonY + 120, 350, 80, "2. REGISTER", sf::Color(0, 255, 100), false);
    
    // Corner decorations
    for (int i = 0; i < 4; i++) {
        float x = (i % 2 == 0) ? 50 : SCREEN_WIDTH - 50;
        float y = (i < 2) ? 50 : SCREEN_HEIGHT - 50;
        sf::CircleShape corner(8);
        corner.setPosition(sf::Vector2f(x, y));
        corner.setFillColor(sf::Color(0, 255, 255, 150 + (int)(50 * sin(animationTime * 2))));
        window->draw(corner);
        
        sf::RectangleShape line1(sf::Vector2f(40, 2));
        line1.setPosition(sf::Vector2f(x + (i % 2 == 0 ? 8 : -48), y + 8));
        line1.setFillColor(sf::Color(0, 255, 255, 100));
        window->draw(line1);
        
        sf::RectangleShape line2(sf::Vector2f(2, 40));
        line2.setPosition(sf::Vector2f(x + 8, y + (i < 2 ? 8 : -48)));
        line2.setFillColor(sf::Color(0, 255, 255, 100));
        window->draw(line2);
    }
    
    sf::Text info(font, "[ESC] Exit", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 60.f, SCREEN_HEIGHT - 80.f));
    info.setFillColor(sf::Color(100, 200, 255));
    window->draw(info);
}

void MenuManager::showLoginScreen() {
    sf::Text title(font, "LOGIN", 70);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 150.f, 80.f));
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    // Center panel
    float panelX = SCREEN_WIDTH/2 - 350.f;
    float panelY = 250.f;
    sf::RectangleShape panel(sf::Vector2f(700.f, 380.f));
    panel.setPosition(sf::Vector2f(panelX, panelY));
    panel.setFillColor(sf::Color(20, 20, 30));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color::Cyan);
    window->draw(panel);
    
    sf::Text userLabel(font, "Username:", 32);
    userLabel.setPosition(sf::Vector2f(panelX + 40.f, panelY + 50.f));
    userLabel.setFillColor(sf::Color(150, 150, 150));
    window->draw(userLabel);
    
    sf::RectangleShape userBox(sf::Vector2f(600.f, 50.f));
    userBox.setPosition(sf::Vector2f(panelX + 40.f, panelY + 100.f));
    userBox.setFillColor(sf::Color(40, 40, 50));
    userBox.setOutlineThickness(2.f);
    userBox.setOutlineColor(inputtingUsername ? sf::Color::Yellow : sf::Color(80, 80, 90));
    window->draw(userBox);
    
    sf::Text userInput(font, usernameInput + (inputtingUsername ? "_" : ""), 28);
    userInput.setPosition(sf::Vector2f(panelX + 55.f, panelY + 105.f));
    userInput.setFillColor(sf::Color::White);
    window->draw(userInput);
    
    sf::Text passLabel(font, "Password:", 32);
    passLabel.setPosition(sf::Vector2f(panelX + 40.f, panelY + 180.f));
    passLabel.setFillColor(sf::Color(150, 150, 150));
    window->draw(passLabel);
    
    sf::RectangleShape passBox(sf::Vector2f(600.f, 50.f));
    passBox.setPosition(sf::Vector2f(panelX + 40.f, panelY + 230.f));
    passBox.setFillColor(sf::Color(40, 40, 50));
    passBox.setOutlineThickness(2.f);
    passBox.setOutlineColor(!inputtingUsername ? sf::Color::Yellow : sf::Color(80, 80, 90));
    window->draw(passBox);
    
    string passDisplay = "";
    for (size_t i = 0; i < passwordInput.length(); i++) passDisplay += "*";
    sf::Text passInput(font, passDisplay + (!inputtingUsername ? "_" : ""), 28);
    passInput.setPosition(sf::Vector2f(panelX + 55.f, panelY + 235.f));
    passInput.setFillColor(sf::Color::White);
    window->draw(passInput);
    
    sf::Text info(font, "ENTER - Next/Login  |  ESC - Back", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 350.f, panelY + 330.f));
    info.setFillColor(sf::Color(150, 150, 150));
    window->draw(info);
}

void MenuManager::showRegisterScreen() {
    sf::Text title(font, "REGISTER", 70);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 180.f, 80.f));
    title.setFillColor(sf::Color::Green);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    // Center panel
    float panelX = SCREEN_WIDTH/2 - 350.f;
    float panelY = 250.f;
    sf::RectangleShape panel(sf::Vector2f(700.f, 380.f));
    panel.setPosition(sf::Vector2f(panelX, panelY));
    panel.setFillColor(sf::Color(20, 20, 30));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color::Green);
    window->draw(panel);
    
    sf::Text userLabel(font, "Username:", 32);
    userLabel.setPosition(sf::Vector2f(panelX + 40.f, panelY + 50.f));
    userLabel.setFillColor(sf::Color(150, 150, 150));
    window->draw(userLabel);
    
    sf::RectangleShape userBox(sf::Vector2f(600.f, 50.f));
    userBox.setPosition(sf::Vector2f(panelX + 40.f, panelY + 100.f));
    userBox.setFillColor(sf::Color(40, 40, 50));
    userBox.setOutlineThickness(2.f);
    userBox.setOutlineColor(inputtingUsername ? sf::Color::Yellow : sf::Color(80, 80, 90));
    window->draw(userBox);
    
    sf::Text userInput(font, usernameInput + (inputtingUsername ? "_" : ""), 28);
    userInput.setPosition(sf::Vector2f(panelX + 55.f, panelY + 105.f));
    userInput.setFillColor(sf::Color::White);
    window->draw(userInput);
    
    sf::Text passLabel(font, "Password:", 32);
    passLabel.setPosition(sf::Vector2f(panelX + 40.f, panelY + 180.f));
    passLabel.setFillColor(sf::Color(150, 150, 150));
    window->draw(passLabel);
    
    sf::RectangleShape passBox(sf::Vector2f(600.f, 50.f));
    passBox.setPosition(sf::Vector2f(panelX + 40.f, panelY + 230.f));
    passBox.setFillColor(sf::Color(40, 40, 50));
    passBox.setOutlineThickness(2.f);
    passBox.setOutlineColor(!inputtingUsername ? sf::Color::Yellow : sf::Color(80, 80, 90));
    window->draw(passBox);
    
    string passDisplay = "";
    for (size_t i = 0; i < passwordInput.length(); i++) passDisplay += "*";
    sf::Text passInput(font, passDisplay + (!inputtingUsername ? "_" : ""), 28);
    passInput.setPosition(sf::Vector2f(panelX + 55.f, panelY + 235.f));
    passInput.setFillColor(sf::Color::White);
    window->draw(passInput);
    
    sf::Text info(font, "ENTER - Next/Register  |  ESC - Back", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 350.f, panelY + 330.f));
    info.setFillColor(sf::Color(150, 150, 150));
    window->draw(info);
}

void MenuManager::showGameMenu() {
    if (!currentPlayer) return;
    
    // HD-centered banner
    sf::RectangleShape banner(sf::Vector2f(1000.f, 80.f));
    banner.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 500.f, 40.f));
    banner.setFillColor(sf::Color(50, 50, 70));
    banner.setOutlineThickness(3.f);
    banner.setOutlineColor(sf::Color::Yellow);
    window->draw(banner);
    
    sf::Text title(font, "Welcome, " + currentPlayer->username + "!", 40);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 350.f, 50.f));
    title.setFillColor(sf::Color::Yellow);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    string options[] = {
        "1. Single Player Mode",
        "2. Player Profile",
        "3. Friend System",
        "4. Leaderboard",
        "5. Inventory/Themes",
        "6. Matchmaking",
        "7. Save Game",
        "8. Load Game",
        "9. Multiplayer Mode",
        "0. Select Level"
    };
    
    sf::Color optionColors[] = {
        sf::Color::Green,
        sf::Color::Cyan,
        sf::Color::Magenta,
        sf::Color::Yellow,
        sf::Color(255, 165, 0),
        sf::Color::Red,
        sf::Color(100, 200, 255),
        sf::Color(200, 100, 255)
    };
    
    int optionCount = 10;
    float startX = SCREEN_WIDTH/2 - 650.f;
    for (int i = 0; i < optionCount; i++) {
        int col = i % 2;
        int row = i / 2;
        float xPos = startX + col * 650.f;
        float yPos = 160.f + row * 110.f;
        
        sf::RectangleShape box(sf::Vector2f(600.f, 85.f));
        box.setPosition(sf::Vector2f(xPos, yPos));
        box.setFillColor(sf::Color(30, 30, 40));
        box.setOutlineThickness(3.f);
        box.setOutlineColor(optionColors[i % 8]);
        window->draw(box);
        
        sf::Text opt(font, options[i], 32);
        opt.setPosition(sf::Vector2f(xPos + 40.f, yPos + 20.f));
        opt.setFillColor(optionColors[i % 8]);
        opt.setStyle(sf::Text::Bold);
        window->draw(opt);
    }
    
    sf::Text logout(font, "Press ESC to Logout", 26);
    logout.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 200.f, SCREEN_HEIGHT - 80.f));
    logout.setFillColor(sf::Color(150, 150, 150));
    window->draw(logout);
}

void MenuManager::showProfile() {
    if (!currentPlayer) return;
    
    sf::Text title(font, "PLAYER PROFILE", 50);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 200.f, 80.f));
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    float panelX = SCREEN_WIDTH/2 - 350.f;
    float yPos = 200.f;
    
    // Username
    sf::Text username(font, "Username: " + currentPlayer->username, 28);
    username.setPosition(sf::Vector2f(panelX, yPos));
    username.setFillColor(sf::Color::White);
    window->draw(username);
    yPos += 50.f;
    
    // Total Points
    sf::Text totalPts(font, "Total Points: " + to_string(currentPlayer->totalPoints), 28);
    totalPts.setPosition(sf::Vector2f(panelX, yPos));
    totalPts.setFillColor(sf::Color::Yellow);
    window->draw(totalPts);
    yPos += 50.f;
    
    // Match History
    sf::Text history(font, "Match History: " + to_string(currentPlayer->wins) + " Wins, " + 
                     to_string(currentPlayer->losses) + " Losses", 28);
    history.setPosition(sf::Vector2f(panelX, yPos));
    history.setFillColor(sf::Color::Green);
    window->draw(history);
    yPos += 60.f;
    
    // Friends List
    sf::Text friendsLabel(font, "Friends:", 28);
    friendsLabel.setPosition(sf::Vector2f(panelX, yPos));
    friendsLabel.setFillColor(sf::Color::Magenta);
    window->draw(friendsLabel);
    yPos += 40.f;
    
    string friendsList = currentPlayer->friends.serialize();
    if (friendsList.empty()) {
        sf::Text noFriends(font, "No friends yet", 22);
        noFriends.setPosition(sf::Vector2f(panelX + 30.f, yPos));
        noFriends.setFillColor(sf::Color(150, 150, 150));
        window->draw(noFriends);
    } else {
        // Parse and display friends list
        string current = "";
        int friendNum = 1;
        for (int i = 0; i <= friendsList.length(); i++) {
            if (i == friendsList.length() || friendsList[i] == ',') {
                if (!current.empty()) {
                    sf::Text friendName(font, to_string(friendNum) + ". " + current, 22);
                    friendName.setPosition(sf::Vector2f(panelX + 30.f, yPos));
                    friendName.setFillColor(sf::Color::White);
                    window->draw(friendName);
                    yPos += 30.f;
                    friendNum++;
                    current = "";
                }
            } else {
                current += friendsList[i];
            }
        }
    }
    
    sf::Text info(font, "ESC - Back", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 60.f, SCREEN_HEIGHT - 100.f));
    info.setFillColor(sf::Color(150, 150, 150));
    window->draw(info);
}

void MenuManager::showFriends() {
    if (!currentPlayer) return;
    
    sf::Text title(font, "FRIEND SYSTEM", 50);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 220.f, 80.f));
    title.setFillColor(sf::Color::Magenta);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    float panelX = SCREEN_WIDTH/2 - 350.f;
    float yPos = 180.f;
    
    sf::Text searchLabel(font, "Search & Add Friend:", 28);
    searchLabel.setPosition(sf::Vector2f(panelX, yPos));
    searchLabel.setFillColor(sf::Color::Cyan);
    window->draw(searchLabel);
    yPos += 40.f;
    
    string searchDisplay = searchingFriend ? "> " + friendSearchInput + "_ (Press ENTER to send)" : "[Press TAB to search]";
    sf::Text searchBox(font, searchDisplay, 20);
    searchBox.setPosition(sf::Vector2f(panelX + 30.f, yPos));
    searchBox.setFillColor(searchingFriend ? sf::Color::White : sf::Color(150, 150, 150));
    window->draw(searchBox);
    yPos += 50.f;
    
    sf::Text requestsLabel(font, "Pending Requests:", 28);
    requestsLabel.setPosition(sf::Vector2f(panelX, yPos));
    requestsLabel.setFillColor(sf::Color::Yellow);
    window->draw(requestsLabel);
    yPos += 30.f;
    
    string requestsList = currentPlayer->requests.serialize();
    if (requestsList.empty()) {
        sf::Text noRequests(font, "No pending requests", 20);
        noRequests.setPosition(sf::Vector2f(panelX + 30.f, yPos));
        noRequests.setFillColor(sf::Color(150, 150, 150));
        window->draw(noRequests);
        yPos += 30.f;
    } else {
        string current = "";
        int requestNum = 1;
        for (int i = 0; i <= requestsList.length(); i++) {
            if (i == requestsList.length() || requestsList[i] == ',') {
                if (!current.empty()) {
                    string displayText = to_string(requestNum) + ". " + current + 
                                       "  [A-Accept] [R-Reject]";
                    sf::Text requestText(font, displayText, 20);
                    requestText.setPosition(sf::Vector2f(panelX + 30.f, yPos));
                    requestText.setFillColor(sf::Color::White);
                    window->draw(requestText);
                    yPos += 30.f;
                    requestNum++;
                    current = "";
                }
            } else {
                current += requestsList[i];
            }
        }
    }
    yPos += 20.f;
    
    sf::Text friendsLabel(font, "Your Friends:", 28);
    friendsLabel.setPosition(sf::Vector2f(panelX, yPos));
    friendsLabel.setFillColor(sf::Color::Green);
    window->draw(friendsLabel);
    yPos += 35.f;
    
    string friendsList = currentPlayer->friends.serialize();
    sf::Text friendsText(font, friendsList.empty() ? "No friends yet" : friendsList, 20);
    friendsText.setPosition(sf::Vector2f(panelX + 30.f, yPos));
    friendsText.setFillColor(sf::Color::White);
    window->draw(friendsText);
    
    sf::Text controls(font, "[TAB] Search  [ENTER] Send  [A] Accept  [R] Reject  [ESC] Back", 20);
    controls.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 400.f, SCREEN_HEIGHT - 100.f));
    controls.setFillColor(sf::Color(200, 200, 200));
    window->draw(controls);
}

void MenuManager::showLeaderboard() {
    float panelWidth = 900.f;
    float panelX = SCREEN_WIDTH/2 - panelWidth/2;
    sf::RectangleShape panel(sf::Vector2f(panelWidth, 700.f));
    panel.setPosition(sf::Vector2f(panelX, 150.f));
    panel.setFillColor(sf::Color(5, 5, 15, 230));
    panel.setOutlineThickness(4);
    panel.setOutlineColor(sf::Color(0, 255, 255, 150));
    window->draw(panel);
    
    sf::Text title(font, "LEADERBOARD - TOP 10", 50);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 300.f, 80.f));
    title.setFillColor(sf::Color(255, 215, 0));
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    sf::Text info(font, "Top Players Ranked by Total Points", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 220.f, 180.f));
    info.setFillColor(sf::Color(200, 200, 200));
    window->draw(info);
    
    PlayerArray& allPlayers = authManager->getAllUsers();
    ScoreHeap leaderboard;
    for (int i = 0; i < allPlayers.size(); i++) {
        Player* p = allPlayers.get(i);
        if (p) {
            leaderboard.insert(p->username, p->totalPoints);
        }
    }
    
    ScoreEntry* scores = leaderboard.getSortedArray();
    int count = leaderboard.size();
    
    float yPos = 230.f;
    for (int i = 0; i < count && i < 10; i++) {
        string rankStr = to_string(i + 1) + ". ";
        
        // Find player to get their playerID
        string displayID = scores[i].username; // Fallback to username
        for (int j = 0; j < allPlayers.size(); j++) {
            Player* p = allPlayers.get(j);
            if (p && p->username == scores[i].username) {
                if (!p->playerID.empty()) {
                    displayID = p->playerID;
                }
                break;
            }
        }
        
        sf::Text entry(font, rankStr + displayID + ": " + to_string(scores[i].score) + " pts", 26);
        entry.setPosition(sf::Vector2f(panelX + 50.f, yPos));
        entry.setFillColor(i < 3 ? sf::Color::Yellow : sf::Color::White);
        window->draw(entry);
        yPos += 40.f;
    }
    
    delete[] scores;
    
    sf::Text back(font, "ESC - Back", 22);
    back.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 60.f, SCREEN_HEIGHT - 100.f));
    back.setFillColor(sf::Color(150, 150, 150));
    window->draw(back);
}

void MenuManager::showInventory() {
    sf::Text title(font, "THEME INVENTORY", 50);
    title.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 250.f, 60.f));
    title.setFillColor(sf::Color(255, 165, 0));
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    float panelX = SCREEN_WIDTH/2 - 400.f;
    float yPos = 140.f;
    
    sf::Text info(font, "Customize Your Character's Appearance", 22);
    info.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 270.f, yPos));
    info.setFillColor(sf::Color(200, 200, 200));
    window->draw(info);
    yPos += 40.f;
    
    sf::Text searchLabel(font, "Search by Theme ID:", 24);
    searchLabel.setPosition(sf::Vector2f(panelX, yPos));
    searchLabel.setFillColor(sf::Color::Cyan);
    window->draw(searchLabel);
    yPos += 35.f;
    
    string searchDisplay = searchingTheme ? "> " + themeSearchInput + "_" : "[Press S to search by ID or Name]";
    sf::Text searchBox(font, searchDisplay, 20);
    searchBox.setPosition(sf::Vector2f(panelX + 30.f, yPos));
    searchBox.setFillColor(searchingTheme ? sf::Color::White : sf::Color(150, 150, 150));
    window->draw(searchBox);
    yPos += 40.f;
    
    Theme* currentTheme = themeInventory.search(selectedThemeID);
    if (currentTheme) {
        sf::Text selectedLabel(font, "Currently Selected:", 22);
        selectedLabel.setPosition(sf::Vector2f(panelX, yPos));
        selectedLabel.setFillColor(sf::Color::Yellow);
        window->draw(selectedLabel);
        yPos += 32.f;
        
        sf::RectangleShape themeBox(sf::Vector2f(45.f, 30.f));
        themeBox.setPosition(sf::Vector2f(panelX + 30.f, yPos));
        themeBox.setFillColor(currentTheme->color);
        themeBox.setOutlineThickness(2.f);
        themeBox.setOutlineColor(sf::Color::White);
        window->draw(themeBox);
        
        string themeInfo = "  ID: " + to_string(currentTheme->id) + " - " + currentTheme->name;
        sf::Text selectedText(font, themeInfo, 20);
        selectedText.setPosition(sf::Vector2f(panelX + 85.f, yPos + 3.f));
        selectedText.setFillColor(sf::Color::White);
        window->draw(selectedText);
        yPos += 30.f;
        
        sf::Text descText(font, "\"" + currentTheme->description + "\"", 16);
        descText.setPosition(sf::Vector2f(panelX + 85.f, yPos));
        descText.setFillColor(sf::Color(200, 200, 200));
        descText.setStyle(sf::Text::Italic);
        window->draw(descText);
        yPos += 35.f;
    }
    
    sf::Text allThemesLabel(font, "Available Themes (Sorted by ID):", 24);
    allThemesLabel.setPosition(sf::Vector2f(panelX, yPos));
    allThemesLabel.setFillColor(sf::Color::Green);
    window->draw(allThemesLabel);
    yPos += 30.f;
    
    Theme themes[20];
    int count = 0;
    themeInventory.getThemesInOrder(themes, count);
    
    for (int i = 0; i < count; i++) {
        float xOffset = (i % 2 == 0) ? panelX + 30.f : panelX + 420.f;
        float yOffset = yPos + (i / 2) * 32.f;
        
        sf::RectangleShape colorBox(sf::Vector2f(35.f, 24.f));
        colorBox.setPosition(sf::Vector2f(xOffset, yOffset));
        colorBox.setFillColor(themes[i].color);
        colorBox.setOutlineThickness(1.f);
        colorBox.setOutlineColor(sf::Color::White);
        window->draw(colorBox);
        
        string themeText = to_string(themes[i].id) + ". " + themes[i].name;
        sf::Text themeLabel(font, themeText, 18);
        themeLabel.setPosition(sf::Vector2f(xOffset + 40.f, yOffset));
        themeLabel.setFillColor(themes[i].id == selectedThemeID ? sf::Color::Yellow : sf::Color::White);
        window->draw(themeLabel);
    }
    
    sf::Text controls(font, "[S] Search  [0-9] Quick-Select  [ENTER] Apply  [ESC] Back", 20);
    controls.setPosition(sf::Vector2f(SCREEN_WIDTH/2 - 370.f, SCREEN_HEIGHT - 100.f));
    controls.setFillColor(sf::Color(200, 200, 200));
    window->draw(controls);
}

void MenuManager::showMatchmaking() {
    checkForMatch();
    
    sf::Text title(font, "MATCHMAKING QUEUE", 40);
    title.setPosition(sf::Vector2f(150.f, 30.f));
    title.setFillColor(sf::Color::Red);
    title.setStyle(sf::Text::Bold);
    window->draw(title);
    
    sf::Text info(font, "Priority Queue - Highest Total Points First", 18);
    info.setPosition(sf::Vector2f(150.f, 90.f));
    info.setFillColor(sf::Color::Yellow);
    window->draw(info);
    
    if (currentPlayer) {
        sf::Text playerInfo(font, "Your Total Points: " + to_string(currentPlayer->getTotalPoints()), 20);
        playerInfo.setPosition(sf::Vector2f(150.f, 130.f));
        playerInfo.setFillColor(sf::Color::Cyan);
        playerInfo.setStyle(sf::Text::Bold);
        window->draw(playerInfo);
        
        sf::Text recordInfo(font, "Record: " + to_string(currentPlayer->getWins()) + "W - " + 
                           to_string(currentPlayer->getLosses()) + "L", 18);
        recordInfo.setPosition(sf::Vector2f(150.f, 160.f));
        recordInfo.setFillColor(sf::Color::White);
        window->draw(recordInfo);
    }
    
    int queueSize = matchQueue.getCount();
    sf::Text queueStatus(font, "Players in Queue: " + to_string(queueSize), 22);
    queueStatus.setPosition(sf::Vector2f(150.f, 200.f));
    queueStatus.setFillColor(sf::Color::Green);
    queueStatus.setStyle(sf::Text::Bold);
    window->draw(queueStatus);
    
    if (queueSize > 0) {
        sf::Text waitingTitle(font, "Waiting Players (by priority):", 18);
        waitingTitle.setPosition(sf::Vector2f(150.f, 240.f));
        waitingTitle.setFillColor(sf::Color(200, 200, 200));
        window->draw(waitingTitle);
        
        Player* waitingPlayers[10];
        int count = 0;
        matchQueue.getWaitingPlayers(waitingPlayers, count);
        
        for (int i = 0; i < count; i++) {
            string playerLine = to_string(i + 1) + ". " + 
                                    waitingPlayers[i]->username + 
                                    " - " + to_string(waitingPlayers[i]->getTotalPoints()) + " pts";
            sf::Text playerText(font, playerLine, 16);
            playerText.setPosition(sf::Vector2f(170.f, 270.f + i * 25.f));
            playerText.setFillColor(sf::Color::White);
            window->draw(playerText);
        }
    }
    
    float yPos = 450.f;
    if (inMatchQueue) {
        sf::Text searching(font, "SEARCHING FOR MATCH...", 24);
        searching.setPosition(sf::Vector2f(200.f, yPos));
        searching.setFillColor(sf::Color::Yellow);
        searching.setStyle(sf::Text::Bold);
        window->draw(searching);
        
        sf::Text searchTime(font, "Time: " + to_string((int)matchSearchTime) + "s", 18);
        searchTime.setPosition(sf::Vector2f(270.f, yPos + 30.f));
        searchTime.setFillColor(sf::Color::White);
        window->draw(searchTime);
        
        sf::Text cancel(font, "SPACE - Leave Queue", 20);
        cancel.setPosition(sf::Vector2f(230.f, yPos + 60.f));
        cancel.setFillColor(sf::Color::Red);
        window->draw(cancel);
        
        matchSearchTime += 1.0f / 60.0f;
    } else {
        sf::Text join(font, "ENTER - Join Queue", 22);
        join.setPosition(sf::Vector2f(250.f, yPos));
        join.setFillColor(sf::Color::Green);
        join.setStyle(sf::Text::Bold);
        window->draw(join);
    }
    
    sf::Text back(font, "ESC - Back to Menu", 20);
    back.setPosition(sf::Vector2f(260.f, 540.f));
    back.setFillColor(sf::Color(150, 150, 150));
    window->draw(back);
}

void MenuManager::login() {
    if (usernameInput.empty() || passwordInput.empty()) {
        cout << "\nError: Username and password cannot be empty!" << endl;
        return;
    }
    
    Player* player = authManager->login(usernameInput, passwordInput);
    
    if (player) {
        currentPlayer = player;
        // Apply saved theme from users.txt
        selectedThemeID = currentPlayer->getThemeID() <= 0 ? 1 : currentPlayer->getThemeID();
        Theme* t = themeInventory.search(selectedThemeID);
        if (t) currentPlayer->setThemeColor(t->color);
        currentScreen = GAME_MENU;
    } else {
        cout << "Login attempt failed." << endl;
    }
    
    usernameInput.clear();
    passwordInput.clear();
    inputtingUsername = true;
}

void MenuManager::registerUser() {
    if (usernameInput.empty() || passwordInput.empty()) {
        cout << "\nError: Username and password cannot be empty!" << endl;
        return;
    }
    
    if (authManager->registerUser(usernameInput, passwordInput)) {
        cout << "\nYou can now login with your credentials." << endl;
        currentScreen = LOGIN;
    } else {
        cout << "Registration attempt failed." << endl;
    }
    
    usernameInput.clear();
    passwordInput.clear();
    inputtingUsername = true;
}

void MenuManager::logout() {
    if (authManager) {
        authManager->saveUsers();
    }
    currentPlayer = nullptr;
    currentScreen = MAIN_MENU;
    cout << "Logged out successfully." << endl;
}

void MenuManager::startGame() {
    if (gameEngine) {
        delete gameEngine;
    }
    
    if (currentPlayer) {
        currentPlayer->setLives(5);
        currentPlayer->setScore(0);
        cout << "Starting new game - Lives reset to 5" << endl;
    }
    
    gameEngine = new GameEngine();
    gameEngine->setDifficultyLevel(selectedLevel);
    gameEngine->setPlayer1(currentPlayer);
    // Give player an initial power-up to verify Space activation
    currentPlayer->setPowerUps(currentPlayer->getPowerUps() + 1);
    gameEngine->run();
    
    if (currentPlayer) {
        int earnedPoints = currentPlayer->getScore();
        currentPlayer->setTotalPoints(currentPlayer->getTotalPoints() + earnedPoints);
        cout << "Game ended! Earned " << earnedPoints << " points. Total: " 
                  << currentPlayer->getTotalPoints() << endl;
        
        if (authManager) {
            authManager->saveUsers();
        }
    }
    
    currentScreen = GAME_MENU;
}

void MenuManager::startLocalTwoPlayer() {
    if (gameEngine) {
        delete gameEngine;
    }

    if (!currentPlayer) {
        cout << "Please login to start local multiplayer." << endl;
        return;
    }

    // Reset P1 basic stats
    currentPlayer->setLives(5);
    currentPlayer->setScore(0);

    // Create local Player 2 with alternate controls and a distinct color
    Player* localP2 = new Player("Player2", "");
    localP2->setControls(sf::Keyboard::Key::W,
                         sf::Keyboard::Key::S,
                         sf::Keyboard::Key::A,
                         sf::Keyboard::Key::D);
    localP2->setLives(5);
    localP2->setScore(0);
    localP2->setThemeColor(sf::Color::Red);
    // Give initial power-ups to both players so Space works immediately
    currentPlayer->setPowerUps(currentPlayer->getPowerUps() + 1);
    localP2->setPowerUps(localP2->getPowerUps() + 1);

    cout << "Starting Multiplayer Mode (P1: arrows, P2: WASD)" << endl;

    gameEngine = new GameEngine();
    gameEngine->setDifficultyLevel(selectedLevel);
    gameEngine->startMultiplayer(currentPlayer, localP2);

    currentScreen = PLAYING;
    gameEngine->run();
    currentScreen = GAME_MENU;

    // Accumulate earned points into totals
    int p1Earned = currentPlayer->getScore();
    currentPlayer->setTotalPoints(currentPlayer->getTotalPoints() + p1Earned);

    int p2Earned = localP2->getScore();
    localP2->setTotalPoints(localP2->getTotalPoints() + p2Earned);

    cout << "Local match completed!" << endl;
    cout << currentPlayer->username << ": " << p1Earned << " pts" << endl;
    cout << localP2->username << ": " << p2Earned << " pts" << endl;

    // Cleanup local player 2
    delete localP2;

    if (authManager) {
        authManager->saveUsers();
    }
}

void MenuManager::saveGame() {
    if (!currentPlayer || !gameEngine) {
        cout << "No active game to save!" << endl;
        return;
    }
    
    lastSaveID = gameEngine->saveGame();
    
    if (!lastSaveID.empty()) {
        cout << "\n=== GAME SAVED SUCCESSFULLY ===" << endl;
        cout << "Your Save ID: " << lastSaveID << endl;
        cout << "Use this ID to load your game later!" << endl;
        cout << "===============================" << endl;
    } else {
        cout << "Failed to save game!" << endl;
    }
}

void MenuManager::loadGame() {
    if (!currentPlayer || !gameEngine) {
        cout << "Cannot load game - no active session!" << endl;
        return;
    }
    
    if (saveIDInput.empty()) {
        cout << "Please enter a Save ID!" << endl;
        return;
    }
    
    if (gameEngine->loadGame(saveIDInput)) {
        cout << "\n=== GAME LOADED SUCCESSFULLY ===" << endl;
        cout << "Save ID: " << saveIDInput << endl;
        cout << "Resuming from saved point..." << endl;
        cout << "================================" << endl;
        
        currentScreen = PLAYING;
        gameEngine->run();
        currentScreen = GAME_MENU;
    } else {
        cout << "Failed to load game! Check Save ID." << endl;
    }
    
    saveIDInput.clear();
}

void MenuManager::joinMatchmaking() {
    if (!currentPlayer || inMatchQueue) return;
    
    matchQueue.enqueue(currentPlayer);
    inMatchQueue = true;
    matchSearchTime = 0.0f;
    
    ofstream queueFile("matchmaking_queue.txt", ios::app);
    if (queueFile.is_open()) {
        queueFile << currentPlayer->username << " " 
                  << currentPlayer->getTotalPoints() << " "
                  << time(0) << endl;
        queueFile.close();
    }
    
    cout << "Joined matchmaking queue! Total Points: " << currentPlayer->getTotalPoints() << endl;
    cout << "Players in queue: " << matchQueue.getCount() << endl;
}

void MenuManager::leaveMatchmaking() {
    if (!inMatchQueue) return;
    
    MatchQueue newQueue;
    while (!matchQueue.isEmpty()) {
        Player* p = matchQueue.dequeue();
        if (p != currentPlayer) {
            newQueue.enqueue(p);
        }
    }
    
    while (!newQueue.isEmpty()) {
        matchQueue.enqueue(newQueue.dequeue());
    }
    
    ifstream queueFileRead("matchmaking_queue.txt");
    string remainingNames[50];
    int remainingPoints[50];
    time_t remainingTimes[50];
    int remainingCount = 0;
    
    if (queueFileRead.is_open()) {
        string username;
        int points;
        time_t timestamp;
        
        while (queueFileRead >> username >> points >> timestamp && remainingCount < 50) {
            if (username != currentPlayer->username) {
                remainingNames[remainingCount] = username;
                remainingPoints[remainingCount] = points;
                remainingTimes[remainingCount] = timestamp;
                remainingCount++;
            }
        }
        queueFileRead.close();
    }
    
    ofstream outFile("matchmaking_queue.txt", ios::trunc);
    if (outFile.is_open()) {
        for (int i = 0; i < remainingCount; i++) {
            outFile << remainingNames[i] << " " 
                   << remainingPoints[i] << " " 
                   << remainingTimes[i] << endl;
        }
        outFile.close();
    }
    
    inMatchQueue = false;
    matchSearchTime = 0.0f;
    cout << "Left matchmaking queue." << endl;
}

void MenuManager::checkForMatch() {
    if (!inMatchQueue) return;
    
    // Check if at least 2 players are in queue (matchmaking requires pairing)
    if (matchQueue.getCount() >= 2) {
        // Dequeue the two highest priority players
        Player* player1 = matchQueue.dequeue(); // Highest priority (highest totalPoints)
        Player* player2 = matchQueue.dequeue(); // Second highest priority
        
        if (player1 && player2) {
            cout << "\n=== MATCH FOUND! ===" << endl;
            cout << "Pairing highest priority players:" << endl;
            cout << "Player 1: " << player1->username << " (" << player1->getTotalPoints() << " pts)" << endl;
            cout << "Player 2: " << player2->username << " (" << player2->getTotalPoints() << " pts)" << endl;
            
            // Update file to remove matched players
            ofstream queueFile("matchmaking_queue.txt", ios::trunc);
            if (queueFile.is_open()) {
                // Re-write remaining queue to file
                Player* remaining[50];
                int remainCount = 0;
                matchQueue.getWaitingPlayers(remaining, remainCount);
                
                for (int i = 0; i < remainCount; i++) {
                    queueFile << remaining[i]->username << " " 
                              << remaining[i]->getTotalPoints() << " "
                              << time(0) << endl;
                }
                queueFile.close();
            }
            
            // Set opponent and start match
            if (player1 == currentPlayer) {
                matchedOpponent = player2;
            } else if (player2 == currentPlayer) {
                matchedOpponent = player1;
            } else {
                // Neither is current player - shouldn't happen, re-enqueue
                matchQueue.enqueue(player1);
                matchQueue.enqueue(player2);
                return;
            }
            
            startMatchedGame();
        }
    } else if (matchSearchTime > 45.0f && matchQueue.getCount() == 1) {
        // Timeout - start bot match if only current player in queue
        cout << "No other players available after 45s. Starting practice match with bot..." << endl;
        
        // Clear current player from queue
        matchQueue.dequeue();
        
        ofstream clearFile("matchmaking_queue.txt", ios::trunc);
        clearFile.close();
        
        matchedOpponent = new Player("Bot_" + to_string((int)matchSearchTime), "");
        matchedOpponent->setTotalPoints(currentPlayer->getTotalPoints() - 100);
        startMatchedGame();
    }
}

void MenuManager::startMatchedGame() {
    if (!matchedOpponent) return;
    
    cout << "\n=== MATCH FOUND! ===" << endl;
    cout << "Player 1: " << currentPlayer->username << " (" << currentPlayer->getTotalPoints() << " pts)" << endl;
    cout << "Player 2: " << matchedOpponent->username << " (" << matchedOpponent->getTotalPoints() << " pts)" << endl;
    cout << "Starting game..." << endl;
    
    if (gameEngine) {
        delete gameEngine;
    }
    gameEngine = new GameEngine();
    
    gameEngine->startMultiplayer(currentPlayer, matchedOpponent);
    
    inMatchQueue = false;
    matchSearchTime = 0.0f;
    
    currentScreen = PLAYING;
    gameEngine->run();
    
    // Save updated wins/losses and totalPoints to file
    if (authManager) {
        authManager->saveUsers();
    }
    
    matchedOpponent = nullptr;
    currentScreen = GAME_MENU;
    
    cout << "\nMatch completed!" << endl;
    cout << "Final Scores:" << endl;
    cout << currentPlayer->username << ": " << currentPlayer->getScore() << endl;
    if (matchedOpponent) {
        cout << matchedOpponent->username << ": " << matchedOpponent->getScore() << endl;
    }
}

void MenuManager::sendFriendRequest(string targetUsername) {
    if (!currentPlayer || !authManager) return;
    
    if (targetUsername == currentPlayer->username) {
        cout << "Cannot send friend request to yourself!" << endl;
        return;
    }
    
    // Use hash table for O(1) player lookup
    Player* targetPlayer = authManager->findPlayer(targetUsername);
    
    if (!targetPlayer) {
        cout << "Player '" << targetUsername << "' not found!" << endl;
        return;
    }
    
    if (currentPlayer->friends.contains(targetUsername)) {
        cout << "Already friends with " << targetUsername << "!" << endl;
        return;
    }
    
    if (targetPlayer->requests.contains(currentPlayer->username)) {
        cout << "Friend request already sent to " << targetUsername << "!" << endl;
        return;
    }
    
    if (currentPlayer->requests.contains(targetUsername)) {
        cout << targetUsername << " already sent you a request! Auto-accepting..." << endl;
        acceptFriendRequest(targetUsername);
        return;
    }
    
    targetPlayer->requests.insert(currentPlayer->username);
    
    if (authManager) {
        authManager->saveUsers();
    }
    
    cout << "Friend request sent to " << targetUsername << "!" << endl;
}

void MenuManager::acceptFriendRequest(string senderUsername) {
    if (!currentPlayer || !authManager) return;
    
    if (!currentPlayer->requests.contains(senderUsername)) {
        cout << "No friend request from " << senderUsername << endl;
        return;
    }
    
    // Use hash table for O(1) player lookup
    Player* senderPlayer = authManager->findPlayer(senderUsername);
    
    if (!senderPlayer) {
        cout << "Sender player not found!" << endl;
        return;
    }
    
    currentPlayer->friends.insert(senderUsername);
    senderPlayer->friends.insert(currentPlayer->username);
    
    currentPlayer->requests.remove(senderUsername);
    
    if (authManager) {
        authManager->saveUsers();
    }
    
    cout << "You are now friends with " << senderUsername << "!" << endl;
}

void MenuManager::rejectFriendRequest(string senderUsername) {
    if (!currentPlayer) return;
    
    if (!currentPlayer->requests.contains(senderUsername)) {
        cout << "No friend request from " << senderUsername << endl;
        return;
    }
    
    currentPlayer->requests.remove(senderUsername);
    
    if (authManager) {
        authManager->saveUsers();
    }
    
    cout << "Friend request from " << senderUsername << " rejected." << endl;
}

void MenuManager::showSaveScreen() {
    sf::Text title(font, "SAVE GAME", 40);
    title.setPosition(sf::Vector2f(150.f, 50.f));
    title.setFillColor(sf::Color::Green);
    window->draw(title);
    
    float yPos = 120.f;
    
    sf::Text info(font, "Press ENTER to save your current game progress.", 20);
    info.setPosition(sf::Vector2f(100.f, yPos));
    info.setFillColor(sf::Color::White);
    window->draw(info);
    yPos += 40.f;
    
    sf::Text info2(font, "You will receive a unique Save ID to load later.", 20);
    info2.setPosition(sf::Vector2f(100.f, yPos));
    info2.setFillColor(sf::Color(200, 200, 200));
    window->draw(info2);
    yPos += 60.f;
    
    if (!lastSaveID.empty()) {
        sf::Text savedLabel(font, "Last Saved Game:", 25);
        savedLabel.setPosition(sf::Vector2f(100.f, yPos));
        savedLabel.setFillColor(sf::Color::Yellow);
        window->draw(savedLabel);
        yPos += 35.f;
        
        sf::Text saveIDDisplay(font, "Save ID: " + lastSaveID, 22);
        saveIDDisplay.setPosition(sf::Vector2f(120.f, yPos));
        saveIDDisplay.setFillColor(sf::Color::Cyan);
        window->draw(saveIDDisplay);
        yPos += 30.f;
        
        sf::Text warning(font, "Write down this Save ID!", 18);
        warning.setPosition(sf::Vector2f(120.f, yPos));
        warning.setFillColor(sf::Color::Red);
        window->draw(warning);
        yPos += 60.f;
    }
    
    if (gameEngine && currentPlayer) {
        sf::Text stateLabel(font, "Current Game State:", 22);
        stateLabel.setPosition(sf::Vector2f(100.f, yPos));
        stateLabel.setFillColor(sf::Color(150, 150, 255));
        window->draw(stateLabel);
        yPos += 30.f;
        
        string stateInfo = "Player: " + currentPlayer->username + 
                          "  |  Score: " + to_string(currentPlayer->getScore()) +
                          "  |  Lives: " + to_string(currentPlayer->getLives());
        sf::Text stateText(font, stateInfo, 18);
        stateText.setPosition(sf::Vector2f(120.f, yPos));
        stateText.setFillColor(sf::Color::White);
        window->draw(stateText);
    }
    
    yPos = 480.f;
    sf::Text controls(font, "[ENTER] Save Game    [ESC] Back to Menu", 18);
    controls.setPosition(sf::Vector2f(100.f, yPos));
    controls.setFillColor(sf::Color(200, 200, 200));
    window->draw(controls);
}

void MenuManager::showLoadScreen() {
    sf::Text title(font, "LOAD GAME", 40);
    title.setPosition(sf::Vector2f(150.f, 50.f));
    title.setFillColor(sf::Color::Cyan);
    window->draw(title);
    
    float yPos = 120.f;
    
    sf::Text info(font, "Enter your Save ID to resume your game:", 20);
    info.setPosition(sf::Vector2f(100.f, yPos));
    info.setFillColor(sf::Color::White);
    window->draw(info);
    yPos += 50.f;
    
    sf::Text inputLabel(font, "Save ID:", 22);
    inputLabel.setPosition(sf::Vector2f(100.f, yPos));
    inputLabel.setFillColor(sf::Color::Yellow);
    window->draw(inputLabel);
    yPos += 35.f;
    
    string displayInput = saveIDInput.empty() ? "[Type Save ID here...]" : saveIDInput + "_";
    sf::Text inputBox(font, displayInput, 20);
    inputBox.setPosition(sf::Vector2f(120.f, yPos));
    inputBox.setFillColor(saveIDInput.empty() ? sf::Color(150, 150, 150) : sf::Color::White);
    window->draw(inputBox);
    yPos += 60.f;
    
    sf::Text formatInfo(font, "Format: username_timestamp (e.g., alice_1701234567)", 16);
    formatInfo.setPosition(sf::Vector2f(100.f, yPos));
    formatInfo.setFillColor(sf::Color(150, 150, 150));
    window->draw(formatInfo);
    yPos += 40.f;
    
    if (!lastSaveID.empty()) {
        sf::Text hintLabel(font, "Your last Save ID was:", 18);
        hintLabel.setPosition(sf::Vector2f(100.f, yPos));
        hintLabel.setFillColor(sf::Color(100, 200, 100));
        window->draw(hintLabel);
        yPos += 25.f;
        
        sf::Text hintID(font, lastSaveID, 18);
        hintID.setPosition(sf::Vector2f(120.f, yPos));
        hintID.setFillColor(sf::Color::Green);
        window->draw(hintID);
    }
    
    yPos = 480.f;
    sf::Text controls(font, "[ENTER] Load Game    [BACKSPACE] Delete    [ESC] Back", 18);
    controls.setPosition(sf::Vector2f(100.f, yPos));
    controls.setFillColor(sf::Color(200, 200, 200));
    window->draw(controls);
}

void MenuManager::showLevelSelect() {
    sf::Text title(font, "SELECT LEVEL", 40);
    title.setPosition(sf::Vector2f(250.f, 40.f));
    title.setFillColor(sf::Color::Cyan);
    window->draw(title);

    string levels[] = {
        "1. Easy",
        "2. Medium",
        "3. Hard",
        "4. Very Hard",
        "5. Extreme"
    };

    for (int i = 0; i < 5; i++) {
        sf::Text lvl(font, levels[i], 28);
        lvl.setPosition(sf::Vector2f(300.f, 120.f + i * 60.f));
        lvl.setFillColor((i + 1) == selectedLevel ? sf::Color::Yellow : sf::Color::White);
        window->draw(lvl);
    }

    sf::Text info(font, "Press 1-5 to select level, ESC to back", 18);
    info.setPosition(sf::Vector2f(160.f, 430.f));
    info.setFillColor(sf::Color(150, 150, 150));
    window->draw(info);
}

void MenuManager::initializeThemes() {
    themeInventory.insert(Theme(1, "Classic Blue", "Calm ocean waves and clear sky", sf::Color(100, 149, 237)));
    themeInventory.insert(Theme(2, "Forest Green", "Deep woods and nature trails", sf::Color(34, 139, 34)));
    themeInventory.insert(Theme(3, "Sunset Orange", "Warm evening glow", sf::Color(255, 140, 0)));
    themeInventory.insert(Theme(4, "Royal Purple", "Majestic and mysterious", sf::Color(138, 43, 226)));
    themeInventory.insert(Theme(5, "Ocean Teal", "Tropical waters and coral reefs", sf::Color(0, 128, 128)));
    themeInventory.insert(Theme(6, "Crimson Red", "Bold and passionate energy", sf::Color(220, 20, 60)));
    themeInventory.insert(Theme(7, "Golden Yellow", "Bright sunlight and warmth", sf::Color(255, 215, 0)));
    themeInventory.insert(Theme(8, "Midnight Black", "Starry night and deep space", sf::Color(25, 25, 112)));
    themeInventory.insert(Theme(9, "Hot Pink", "Vibrant and playful style", sf::Color(255, 105, 180)));
    themeInventory.insert(Theme(10, "Lime Green", "Fresh and energetic vibe", sf::Color(50, 205, 50)));
    
    cout << "\n=== AVL TREE INITIALIZED ===" << endl;
    cout << "Loaded 10 themes in self-balancing AVL Tree" << endl;
    cout << "Operations: O(log n) search, insert, traverse" << endl;
    cout << "=============================" << endl;
}

void MenuManager::selectTheme(int themeID) {
    Theme* theme = themeInventory.search(themeID);
    
    if (theme != nullptr) {
        selectedThemeID = themeID;
        cout << "\n=== THEME SELECTED ===" << endl;
        cout << "ID: " << theme->id << endl;
        cout << "Name: " << theme->name << endl;
        cout << "Description: " << theme->description << endl;
        cout << "Color: RGB(" << (int)theme->color.r << ", " 
                  << (int)theme->color.g << ", " << (int)theme->color.b << ")" << endl;
        cout << "======================" << endl;
        
        if (currentPlayer) {
            currentPlayer->setThemeColor(theme->color);
            currentPlayer->setThemeID(themeID);
            cout << "Theme applied to " << currentPlayer->username << "'s character!" << endl;
            if (authManager) authManager->saveUsers();
        }
    } else {
        cout << "Theme ID " << themeID << " not found in AVL Tree!" << endl;
    }
}

void MenuManager::searchThemeByID() {
    if (themeSearchInput.empty()) return;
    
    try {
        int themeID = stoi(themeSearchInput);
        selectTheme(themeID);
    } catch (...) {
        cout << "Invalid theme ID!" << endl;
    }
}

void MenuManager::searchThemeByName() {
    if (themeSearchInput.empty()) return;
    Theme* t = themeInventory.searchByName(themeSearchInput);
    if (t) {
        selectTheme(t->id);
    } else {
        cout << "Theme name '" << themeSearchInput << "' not found!" << endl;
    }
}

void MenuManager::updateParticles(float deltaTime) {
    animationTime += deltaTime;
    
    for (int i = 0; i < particleCount; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].lifetime -= deltaTime * 0.5f;
        
        if (particles[i].x < 0) particles[i].x = 800;
        if (particles[i].x > 800) particles[i].x = 0;
        if (particles[i].y < 0) particles[i].y = 600;
        if (particles[i].y > 600) particles[i].y = 0;
        
        if (particles[i].lifetime <= 0) {
            particles[i].x = rand() % 800;
            particles[i].y = rand() % 600;
            particles[i].vx = (rand() % 100 - 50) / 100.0f;
            particles[i].vy = (rand() % 100 - 50) / 100.0f;
            particles[i].lifetime = 1.0f;
            particles[i].color = sf::Color(100 + rand() % 156, 100 + rand() % 156, 200 + rand() % 56, 150 + rand() % 106);
        }
    }
}

void MenuManager::renderParticles() {
    for (int i = 0; i < particleCount; i++) {
        sf::CircleShape particle(2.0f);
        particle.setPosition(sf::Vector2f(particles[i].x, particles[i].y));
        particle.setFillColor(particles[i].color);
        window->draw(particle);
    }
}

void MenuManager::drawGlowEffect(float x, float y, float radius, sf::Color color) {
    for (int i = 3; i > 0; i--) {
        sf::CircleShape glow(radius * i);
        glow.setPosition(sf::Vector2f(x - radius * i, y - radius * i));
        sf::Color glowColor = color;
        glowColor.a = 30 / i;
        glow.setFillColor(glowColor);
        window->draw(glow);
    }
}

void MenuManager::drawFuturisticButton(float x, float y, float width, float height, string text, sf::Color color, bool hover) {
    if (hover) {
        sf::RectangleShape outerGlow(sf::Vector2f(width + 10, height + 10));
        outerGlow.setPosition(sf::Vector2f(x - 5, y - 5));
        outerGlow.setFillColor(sf::Color(color.r, color.g, color.b, 30));
        window->draw(outerGlow);
    }
    
    sf::RectangleShape button(sf::Vector2f(width, height));
    button.setPosition(sf::Vector2f(x, y));
    button.setFillColor(sf::Color(20, 20, 40, 200));
    button.setOutlineThickness(2);
    button.setOutlineColor(hover ? color : sf::Color(color.r / 2, color.g / 2, color.b / 2, 255));
    window->draw(button);
    
    sf::RectangleShape highlight(sf::Vector2f(width - 4, height - 4));
    highlight.setPosition(sf::Vector2f(x + 2, y + 2));
    highlight.setFillColor(sf::Color(0, 0, 0, 0));
    highlight.setOutlineThickness(1);
    highlight.setOutlineColor(sf::Color(color.r, color.g, color.b, hover ? 150 : 80));
    window->draw(highlight);
    
    if (hover) {
        float scanY = y + (int)(animationTime * 100) % (int)height;
        sf::RectangleShape scanLine(sf::Vector2f(width, 2));
        scanLine.setPosition(sf::Vector2f(x, scanY));
        scanLine.setFillColor(sf::Color(color.r, color.g, color.b, 100));
        window->draw(scanLine);
    }
    
    sf::Text buttonText(font, text, 20);
    sf::FloatRect textBounds = buttonText.getLocalBounds();
    float textWidth = textBounds.size.x;
    float textHeight = textBounds.size.y;
    buttonText.setPosition(sf::Vector2f(x + (width - textWidth) / 2, y + (height - textHeight) / 2 - 5));
    buttonText.setFillColor(hover ? color : sf::Color::White);
    buttonText.setStyle(sf::Text::Bold);
    window->draw(buttonText);
}

void MenuManager::playClickSound() {
    if (clickSound) clickSound->play();
}

void MenuManager::playHoverSound() {
    if (hoverSound) hoverSound->play();
}
