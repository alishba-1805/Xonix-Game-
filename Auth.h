/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#ifndef AUTH_H
#define AUTH_H

#include <string>
#include "PlayerMap.h"
#include "PlayerArray.h"
#include "Player.h"

using namespace std;

class AuthManager {
private:
    PlayerMap userMap;
    PlayerArray allUsers;

public:
    AuthManager();
    
    ~AuthManager();
    
    void loadUsers();
    
    bool registerUser(string username, string password);
    bool registerUser(string username, string password, string email, string nickname);
    
    Player* login(string username, string password);
    
    // Validation methods
    bool isUsernameValid(string username);
    bool isPasswordStrong(string password);
    bool isEmailValid(string email);
    string generatePlayerID(string username);
    
    void saveUsers();
    
    // Expose map lookup if needed elsewhere
    Player* findPlayer(string username);
    
    PlayerArray& getAllUsers() { return allUsers; }
    
    // Fast O(1) player lookup using hash table
    // Implemented in .cpp for clarity
};

#endif
