/*
 * Xonix Game - Data Structure Project
 * Name: Usman Ibrahim    Roll No: 24i-2038
 * Name: Alishba Inam     Roll No: 24i-2036
 */

#include "Player.h"
#include <cmath>

Player::Player() 
    : username(""), password(""), 
      x(0), y(0), dx(0), dy(0),
      score(0), lives(3), consecutiveBonusCount(0),
      powerUps(0), lastPowerUpScore(0),
      totalPoints(0), wins(0), losses(0), themeID(1),
      eloRating(1000), preferredGameMode(0), lastMatchTime(0),
      winStreak(0), maxWinStreak(0),
      themeColor(sf::Color::Cyan),
      keyUp(sf::Keyboard::Key::Up), keyDown(sf::Keyboard::Key::Down),
      keyLeft(sf::Keyboard::Key::Left), keyRight(sf::Keyboard::Key::Right) {
}

Player::Player(string uname, string pass)
    : username(uname), password(pass), email(""), nickname(uname), 
      playerID(""), registrationTime(time(0)),
      x(0), y(0), dx(0), dy(0),
      score(0), lives(3), consecutiveBonusCount(0),
      powerUps(0), lastPowerUpScore(0),
      totalPoints(0), wins(0), losses(0), themeID(1),
      eloRating(1000), preferredGameMode(0), lastMatchTime(0),
      winStreak(0), maxWinStreak(0),
      themeColor(sf::Color::Cyan),
      keyUp(sf::Keyboard::Key::Up), keyDown(sf::Keyboard::Key::Down),
      keyLeft(sf::Keyboard::Key::Left), keyRight(sf::Keyboard::Key::Right) {
}

void Player::setControls(sf::Keyboard::Key up, sf::Keyboard::Key down,
                         sf::Keyboard::Key left, sf::Keyboard::Key right) {
    keyUp = up;
    keyDown = down;
    keyLeft = left;
    keyRight = right;
}

void Player::move() {
    x += dx;
    y += dy;
}

void Player::stop() {
    dx = 0;
    dy = 0;
}

// ELO rating update using standard chess formula
void Player::updateEloRating(int opponentElo, bool won) {
    int K = 32; // K-factor determines rating volatility
    
    // Calculate expected score (probability of win)
    double expectedScore = 1.0 / (1.0 + pow(10.0, (opponentElo - eloRating) / 400.0));
    
    // Calculate rating change
    int actual = won ? 1 : 0;
    int change = (int)(K * (actual - expectedScore));
    
    eloRating += change;
    
    // Ensure rating doesn't go below 0
    if (eloRating < 0) eloRating = 0;
}
