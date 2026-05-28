/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "Auth.h"
#include <fstream>
#include <string>
#include <iostream>
#include <ctime>

AuthManager::AuthManager() {
    loadUsers();
}

AuthManager::~AuthManager() {
    saveUsers();
    for (int i = 0; i < allUsers.size(); i++) {
        delete allUsers.get(i);
    }
}

// Load user data from users.txt file and populate hash table and dynamic array
void AuthManager::loadUsers() {
    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "No existing user database found. Starting fresh." << endl;
        return;
    }
    
    string line;
    int userCount = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        // Parse format: username password email nickname playerID totalPoints wins losses regTime friends
        string username, password, email, nickname, playerID, friendsStr;
        int totalPoints = 0, wins = 0, losses = 0;
        time_t regTime = 0;

        // Manually tokenize by spaces (up to 9 fields, remainder is friends)
        size_t pos = 0, start = 0; int tokenIdx = 0;
        while (tokenIdx < 9) {
            pos = line.find(' ', start);
            if (pos == string::npos) break;
            string token = line.substr(start, pos - start);
            
            if (tokenIdx == 0) username = token;
            else if (tokenIdx == 1) password = token;
            else if (tokenIdx == 2) email = (token == "-" ? "" : token);
            else if (tokenIdx == 3) nickname = (token == "-" ? username : token);
            else if (tokenIdx == 4) playerID = token;
            else if (tokenIdx == 5) totalPoints = stoi(token);
            else if (tokenIdx == 6) wins = stoi(token);
            else if (tokenIdx == 7) losses = stoi(token);
            else if (tokenIdx == 8) regTime = static_cast<time_t>(stoll(token));
            
            start = pos + 1;
            tokenIdx++;
        }
        
        // Remaining string is friends list
        if (start < line.size()) friendsStr = line.substr(start);
        if (!friendsStr.empty() && friendsStr[0] == ' ') friendsStr.erase(0, 1);
        
        // Create player and set all fields
        Player* player = new Player(username, password);
        player->email = email;
        player->nickname = nickname;
        player->playerID = playerID;
        player->registrationTime = regTime;
        player->setTotalPoints(totalPoints);
        player->setWins(wins);
        player->setLosses(losses);
        
        // Parse comma-separated friend list
        if (!friendsStr.empty() && friendsStr != "-") {
            size_t p = 0, s = 0;
            while (true) {
                p = friendsStr.find(',', s);
                string friendName = (p == string::npos) ? friendsStr.substr(s) : friendsStr.substr(s, p - s);
                if (!friendName.empty()) player->friends.insert(friendName);
                if (p == string::npos) break;
                s = p + 1;
            }
        }
        
        // Store in hash table (O(1) lookup) and dynamic array (iteration)
        userMap.insert(username, player);
        allUsers.push_back(player);
        userCount++;
    }
    
    file.close();
    
    cout << "\n========================================" << endl;
    cout << "    USER DATABASE LOADED [OK]" << endl;
    cout << "========================================" << endl;
    cout << "  Total registered users: " << userCount << endl;
    cout << "========================================\n" << endl;
}

// Validate username format and availability
bool AuthManager::isUsernameValid(string username) {
    // Username validation: minimum 3 characters, maximum 20
    if (username.length() < 3) {
        cout << "Error: Username must be at least 3 characters long!" << endl;
        return false;
    }
    
    if (username.length() > 20) {
        cout << "Error: Username cannot exceed 20 characters!" << endl;
        return false;
    }
    
    // Alphanumeric or underscore check without <cctype>
    for (char c : username) {
        bool isAlphaLower = (c >= 'a' && c <= 'z');
        bool isAlphaUpper = (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        if (!(isAlphaLower || isAlphaUpper || isDigit || c == '_')) {
            cout << "Error: Username can only contain letters, numbers, and underscores!" << endl;
            return false;
        }
    }
    
    // Check for duplicate username using O(1) hash table lookup
    if (userMap.search(username) != nullptr) {
        cout << "Error: Username '" << username << "' is already taken!" << endl;
        cout << "Please choose a different username." << endl;
        return false;
    }
    
    return true;
}

// Validate password strength
bool AuthManager::isPasswordStrong(string password) {
    // Minimum length check
    if (password.length() < 6) {
        cout << "Error: Password must be at least 6 characters long!" << endl;
        return false;
    }
    
    // Maximum length check
    if (password.length() > 30) {
        cout << "Error: Password cannot exceed 30 characters!" << endl;
        return false;
    }
    
    // Check for at least one letter and one number (enhanced security)
    bool hasLetter = false;
    bool hasDigit = false;
    
    for (char c : password) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            hasLetter = true;
        }
        if (c >= '0' && c <= '9') {
            hasDigit = true;
        }
    }
    
    if (!hasLetter || !hasDigit) {
        cout << "Error: Password must contain at least one letter and one number!" << endl;
        return false;
    }
    
    return true;
}

// Validate email format (optional field)
bool AuthManager::isEmailValid(string email) {
    if (email.empty()) return true; // Email is optional
    
    // Basic email validation: must contain @ and .
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos);
    
    if (atPos == string::npos || dotPos == string::npos) {
        cout << "Error: Invalid email format! Must contain '@' and '.' domain." << endl;
        return false;
    }
    
    if (atPos == 0 || atPos == email.length() - 1) {
        cout << "Error: Invalid email format!" << endl;
        return false;
    }
    
    return true;
}

// Generate unique player ID based on username and timestamp
string AuthManager::generatePlayerID(string username) {
    time_t now = time(0);
    string id = "PLR_" + username + "_" + to_string(now % 100000);
    return id;
}

// Basic registration (username and password only)
bool AuthManager::registerUser(string username, string password) {
    return registerUser(username, password, "", "");
}

// Enhanced registration with optional email and nickname
bool AuthManager::registerUser(string username, string password, string email, string nickname) {
    cout << "\n=== VALIDATING REGISTRATION DATA ===" << endl;
    
    // Validate username
    if (!isUsernameValid(username)) {
        return false;
    }
    cout << "[OK] Username validation passed" << endl;
    
    // Validate password strength
    if (!isPasswordStrong(password)) {
        return false;
    }
    cout << "[OK] Password strength verified" << endl;
    
    // Validate email (if provided)
    if (!isEmailValid(email)) {
        return false;
    }
    if (!email.empty()) {
        cout << "[OK] Email format validated" << endl;
    }
    
    // Create new player account
    Player* newPlayer = new Player(username, password);
    newPlayer->email = email.empty() ? "none" : email;
    newPlayer->nickname = nickname.empty() ? username : nickname;
    newPlayer->playerID = generatePlayerID(username);
    newPlayer->registrationTime = time(0);
    
    // Store in data structures
    userMap.insert(username, newPlayer);
    allUsers.push_back(newPlayer);
    
    // Persist to file
    saveUsers();
    
    // Display registration confirmation
    cout << "\n========================================" << endl;
    cout << "    REGISTRATION SUCCESSFUL! [OK]" << endl;
    cout << "========================================" << endl;
    cout << "  Username:     " << username << endl;
    cout << "  Player ID:    " << newPlayer->playerID << endl;
    cout << "  Nickname:     " << newPlayer->nickname << endl;
    if (!email.empty()) {
        cout << "  Email:        " << email << endl;
    }
    
    // Convert timestamp to readable format
    char timeStr[100];
    struct tm* timeinfo = localtime(&newPlayer->registrationTime);
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);
    cout << "  Registered:   " << timeStr << endl;
    cout << "========================================" << endl;
    cout << "Your account has been created!" << endl;
    cout << "You can now login and start playing." << endl;
    cout << "========================================\n" << endl;
    
    return true;
}

// Authenticate user with O(1) hash table lookup
Player* AuthManager::login(string username, string password) {
    // Search hash table for username
    Player* player = userMap.search(username);
    
    if (player == nullptr) {
        cout << "\nError: Username '" << username << "' not found!" << endl;
        cout << "Please check your username or register a new account." << endl;
        return nullptr;
    }
    
    if (player->password != password) {
        cout << "\n========================================" << endl;
        cout << "  WRONG CREDENTIALS!" << endl;
        cout << "  Please try again using correct" << endl;
        cout << "  username and password." << endl;
        cout << "========================================" << endl;
        return nullptr;
    }
    
    cout << "\n=== LOGIN SUCCESSFUL ===" << endl;
    cout << "Welcome back, " << username << "!" << endl;
    cout << "Score: " << player->getScore() << endl;
    cout << "Lives: " << player->getLives() << endl;
    cout << "========================" << endl;
    
    return player;
}

// Persist all user data to users.txt file with structured format
void AuthManager::saveUsers() {
    ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Could not save user data!" << endl;
        return;
    }
    
    // File format: username password email nickname playerID totalPoints wins losses regTime friends
    // Example: john pass123 john@email.com Johnny PLR_john_12345 1500 10 5 1234567890 alice,bob
    
    for (int i = 0; i < allUsers.size(); i++) {
        Player* player = allUsers.get(i);
        
        // Convert friend linked list to CSV format
        string friendsList = player->friends.serialize();
        if (friendsList.empty()) {
            friendsList = "-";
        }
        
        // Use '-' for empty optional fields
        string emailField = player->email.empty() ? "-" : player->email;
        string nicknameField = player->nickname.empty() ? player->username : player->nickname;
        
        file << player->username << " " 
             << player->password << " "
             << emailField << " "
             << nicknameField << " "
             << player->playerID << " "
             << player->getTotalPoints() << " "
             << player->getWins() << " "
             << player->getLosses() << " "
             << player->registrationTime << " "
             << friendsList << endl;
    }
    
    file.close();
}

Player* AuthManager::findPlayer(string username) {
    return userMap.search(username);
}
