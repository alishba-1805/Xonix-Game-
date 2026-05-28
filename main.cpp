/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */



#include "MenuManager.h"
#include "Auth.h"
#include <SFML/Graphics.hpp>
#include <ctime>

int main() {
    srand(time(0)); // Initialize random seed for enemy movement
    
    // Create main menu window with professional HD resolution (1920x1080)
    // For fullscreen mode, comment out this line and uncomment the next two lines
    sf::RenderWindow window(sf::VideoMode({1920u, 1080u}), "Xonix Game - Professional Edition");
    
    // FULLSCREEN MODE (uncomment to enable):
    // auto fullscreenModes = sf::VideoMode::getFullscreenModes();
    // sf::RenderWindow window(fullscreenModes[0], "Xonix Game - Professional Edition", sf::Style::Fullscreen);
    
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    
    // Create and set window icon (32x32 "X" logo)
    const unsigned int iconSize = 32;
    std::uint8_t iconPixels[iconSize * iconSize * 4];
    
    // Create a cyan "X" logo on dark background
    for (unsigned int y = 0; y < iconSize; y++) {
        for (unsigned int x = 0; x < iconSize; x++) {
            unsigned int index = (y * iconSize + x) * 4;
            
            // Check if pixel is part of the X shape
            int dx = static_cast<int>(x) - static_cast<int>(y);
            int dy = static_cast<int>(x) - static_cast<int>(iconSize - 1 - y);
            bool isX = (abs(dx) <= 2) || (abs(dy) <= 2);
            
            // Border
            bool isBorder = (x == 0 || x == iconSize-1 || y == 0 || y == iconSize-1);
            
            if (isBorder) {
                iconPixels[index + 0] = 0;   // R
                iconPixels[index + 1] = 255; // G
                iconPixels[index + 2] = 255; // B
                iconPixels[index + 3] = 255; // A
            } else if (isX) {
                iconPixels[index + 0] = 0;   // R - Cyan X
                iconPixels[index + 1] = 255; // G
                iconPixels[index + 2] = 255; // B
                iconPixels[index + 3] = 255; // A
            } else {
                iconPixels[index + 0] = 10;  // R - Dark background
                iconPixels[index + 1] = 10;  // G
                iconPixels[index + 2] = 30;  // B
                iconPixels[index + 3] = 255; // A
            }
        }
    }
    
    window.setIcon(sf::Vector2u(iconSize, iconSize), iconPixels);
    
    // Initialize authentication system (loads users from file)
    AuthManager authManager;
    
    // Initialize menu manager and start game loop
    MenuManager menuManager(&window, &authManager);
    menuManager.run();
    
    return 0;
}
