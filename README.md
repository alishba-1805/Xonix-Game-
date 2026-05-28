# 🎮 Xonix Game - Professional Edition

A modern C++ implementation of the classic Xonix game with advanced data structures and multiplayer features, built as a Data Structures course project.

## 👥 Authors
- **Alishba Inam** - Roll No: 24i-2036
- **Usman Ibrahim** - Roll No: 24i-2038


## 📋 Table of Contents
- [About](#about)
- [Features](#features)
- [Data Structures Implementation](#data-structures-implementation)
- [Technologies Used](#technologies-used)
- [Installation](#installation)
- [How to Play](#how-to-play)
- [Game Modes](#game-modes)
- [Project Structure](#project-structure)
- [Screenshots](#screenshots)
- [Build Instructions](#build-instructions)
- [License](#license)

## 🎯 About

Xonix is a territory-capturing arcade game where players control a marker that draws trails on the game board. The objective is to capture territory while avoiding enemies. This implementation features a comprehensive authentication system, multiplayer support, matchmaking, tournaments, and extensive use of custom data structures.

**Game Objective:** Capture 80% or more of the board while avoiding enemies to win!

## ✨ Features

### 🎮 Game Features
- **Single Player Mode**: Play against AI-controlled enemies with 5 difficulty levels (Easy to Extreme)
- **Multiplayer Mode**: Local 2-player competitive gameplay
- **Dynamic Enemy AI**: Intelligent enemy movement with collision detection
- **Power-ups**: Freeze enemies temporarily to gain advantage
- **Progressive Difficulty**: Increasing challenge with bonus multipliers
- **Save/Load System**: Save game progress and resume later
- **HD Graphics**: 1920x1080 resolution with fullscreen support
- **Audio System**: Background music and sound effects (SFML Audio)
- **Theme Customization**: Multiple color themes for personalization

### 👤 User Management
- **Authentication System**: Secure login and registration
- **Player Profiles**: Track statistics, wins, losses, and high scores
- **Friend System**: Add friends and send friend requests
- **ELO Rating System**: Skill-based player ranking (starting at 1000)
- **Win Streak Tracking**: Monitor consecutive victories

### 🏆 Competitive Features
- **Matchmaking System**: Skill-based player matching using priority queues
- **Leaderboard**: Real-time global rankings with AVL tree
- **Tournament Mode**: Single-elimination bracket system (2-64 players)
- **Game Statistics**: Comprehensive tracking of player performance

### 💾 Advanced Features
- **Undo/Redo System**: Stack-based move history (up to 50 moves)
- **State Timeline**: Branching game state with deque implementation
- **Persistent Storage**: User data and game saves stored in files

## 🔧 Data Structures Implementation

This project demonstrates practical implementation of various data structures:

| Data Structure | Implementation | Use Case | File |
|---------------|----------------|----------|------|
| **Hash Table** | Custom hash map with chaining | O(1) user authentication and lookup | `PlayerMap.h` |
| **Dynamic Array** | Resizable array with auto-expansion | Player list management | `PlayerArray.h` |
| **Singly Linked List** | Custom node-based list | Friend lists and friend requests | `FriendList.h` |
| **Doubly Linked List** | Bidirectional linked list | Tile/point tracking for game state | `TileList.h` |
| **Stack** | LIFO structure | Undo/redo move history (50 moves) | `MoveHistory.h` |
| **Queue** | FIFO structure | Basic matchmaking queue | `MatchQueue.h` |
| **Priority Queue (Min-Heap)** | Binary heap | Skill-based matchmaking and top-10 leaderboard | `MatchmakingHeap.h`, `ScoreHeap.h` |
| **AVL Tree** | Self-balancing BST | Theme inventory and leaderboard rankings | `ThemeTree.h`, `LeaderboardAVL.h` |
| **Binary Tree** | Tournament bracket tree | Single-elimination tournament system | `TournamentBracket.h` |
| **Deque** | Double-ended queue with STL | Game state timeline with branching | `GameStateDeque.h` |

### Key Algorithms
- **AVL Tree Balancing**: Automatic rotations to maintain O(log n) operations
- **Heap Operations**: Heapify-up and heapify-down for priority management
- **Flood Fill**: Territory capture algorithm using DFS
- **Matchmaking Algorithm**: Multi-criteria matching (ELO, wait time, latency)
- **Hash Function**: ASCII sum modulo for username distribution

## 🛠️ Technologies Used

- **Language**: C++11
- **Graphics Library**: SFML 2.x/3.x (Simple and Fast Multimedia Library)
  - Graphics module for rendering
  - Window module for display management
  - System module for system operations
  - Audio module for music and sound effects
- **Build System**: CMake 3.10+
- **Platform**: Cross-platform (Windows, Linux, macOS)

## 📥 Installation

### Prerequisites
- C++ compiler with C++11 support (GCC, Clang, MSVC)
- CMake 3.10 or higher
- SFML 2.x or 3.x library

### Windows Installation

1. **Install SFML**:
   - Download SFML from [https://www.sfml-dev.org/download.php](https://www.sfml-dev.org/download.php)
   - Extract to a directory (e.g., `C:\SFML`)
   - Add SFML to your PATH or set CMAKE_PREFIX_PATH

2. **Clone the Repository**:
   ```bash
   git clone https://github.com/yourusername/xonix-game.git
   cd xonix-game
   ```

3. **Build with CMake**:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

### Linux Installation

1. **Install Dependencies**:
   ```bash
   # Ubuntu/Debian
   sudo apt-get install libsfml-dev cmake g++
   
   # Fedora
   sudo dnf install SFML-devel cmake gcc-c++
   
   # Arch Linux
   sudo pacman -S sfml cmake gcc
   ```

2. **Build the Project**:
   ```bash
   git clone https://github.com/yourusername/xonix-game.git
   cd xonix-game
   mkdir build && cd build
   cmake ..
   make
   ```

### macOS Installation

1. **Install Dependencies** (using Homebrew):
   ```bash
   brew install sfml cmake
   ```

2. **Build the Project**:
   ```bash
   git clone https://github.com/yourusername/xonix-game.git
   cd xonix-game
   mkdir build && cd build
   cmake ..
   make
   ```

## 🎮 How to Play

### Controls

#### Single Player:
- **Arrow Keys**: Move the player
- **Space**: Use freeze power-up (if available)
- **ESC**: Pause/Menu

#### Multiplayer (2 Players):
- **Player 1**: Arrow Keys
- **Player 2**: W, A, S, D keys
- **Space**: Player 1 power-up
- **Shift**: Player 2 power-up

### Gameplay Rules

1. **Capturing Territory**:
   - Move from captured land (colored tiles) onto empty space
   - Draw a trail back to captured land to claim new territory
   - Filled area is calculated using flood-fill algorithm

2. **Scoring**:
   - Points awarded based on % of territory captured
   - Bonus multipliers for consecutive captures
   - Extra power-ups earned at score milestones

3. **Enemies**:
   - 5 enemies move randomly on the board
   - Avoid enemy collision with your trail
   - Freeze power-ups temporarily stop all enemies

4. **Lives**:
   - Start with 3 lives
   - Lose a life when enemy hits your trail
   - Game over when all lives are lost

5. **Winning**:
   - Capture ≥80% of the board to win
   - Higher difficulty = more points
   - Beat high scores to climb leaderboard

### Difficulty Levels

| Level | Enemy Speed | Points Multiplier | Description |
|-------|-------------|-------------------|-------------|
| 1 - Easy | Slow | 1x | Perfect for beginners |
| 2 - Normal | Medium | 1.5x | Balanced gameplay |
| 3 - Hard | Fast | 2x | Challenging experience |
| 4 - Expert | Very Fast | 2.5x | For skilled players |
| 5 - Extreme | Maximum | 3x | Ultimate challenge |

## 🎯 Game Modes

### 1. Single Player
- Choose difficulty level (1-5)
- Compete against AI enemies
- Save and load game progress
- Track personal best scores

### 2. Multiplayer
- Local 2-player competition
- Separate control schemes for each player
- Compete for territory capture
- Winner determined by score

### 3. Matchmaking
- Join matchmaking queue
- Automatic skill-based pairing using ELO rating
- Priority given to players waiting longer
- Supports casual and ranked modes

### 4. Tournament
- Single-elimination bracket (2-64 players)
- Binary tree structure for bracket management
- Automatic advancement of winners
- Champion crowned at the end

## 📁 Project Structure

```
xonix-game/
├── main.cpp                    # Entry point and main game loop
├── CMakeLists.txt             # CMake build configuration
│
├── Core Game Engine
│   ├── GameEngine.h/cpp       # Main game logic and rendering
│   ├── MenuManager.h/cpp      # Menu system and UI management
│   ├── Board.h/cpp            # Game board (25x40 grid)
│   ├── Player.h/cpp           # Player entity and controls
│   └── Enemy.h/cpp            # Enemy AI and movement
│
├── Authentication & Users
│   ├── Auth.h/cpp             # Login/registration system
│   ├── PlayerMap.h            # Hash table for O(1) user lookup
│   └── PlayerArray.h          # Dynamic array for user storage
│
├── Data Structures (Custom Implementations)
│   ├── FriendList.h           # Singly linked list for friends
│   ├── TileList.h             # Doubly linked list for tiles
│   ├── ScoreHeap.h            # Min-heap for top-10 leaderboard
│   ├── LeaderboardAVL.h       # AVL tree for global rankings
│   ├── ThemeTree.h            # AVL tree for theme storage
│   ├── MatchmakingHeap.h      # Priority queue for matchmaking
│   ├── MatchQueue.h/cpp       # Queue for match management
│   ├── MoveHistory.h          # Stack for undo/redo
│   ├── GameStateDeque.h       # Deque for state timeline
│   ├── TournamentBracket.h    # Binary tree for tournaments
│   └── TournamentManager.h    # Tournament orchestration
│
├── Game State & Persistence
│   ├── GameState.h/cpp        # Game save/load system
│   └── saves/                 # Saved game files (.sav)
│
└── Assets
    ├── images/                # Textures and sprites
    ├── sounds/                # Audio files and music
    └── build/
        ├── users.txt          # Registered users database
        └── matchmaking_queue.txt  # Active matchmaking data
```

## 🖼️ Screenshots

![alt text](screenshots/image.png)
![alt text](screenshots/image-1.png)
![alt text](screenshots/image-2.png)
![alt text](screenshots/image-3.png)
![alt text](screenshots/image-4.png)
![alt text](screenshots/image-5.png)
![alt text](screenshots/image-6.png)

## 🔨 Build Instructions

### Using CMake (Recommended)

```bash
# Create build directory
mkdir build && cd build

# Configure project
cmake ..

# Build executable
cmake --build .

# Run the game
./xonix  # Linux/macOS
xonix.exe  # Windows
```

### Manual Compilation (GCC)

```bash
g++ -std=c++11 main.cpp Board.cpp Enemy.cpp Player.cpp Auth.cpp \
    GameEngine.cpp MatchQueue.cpp MenuManager.cpp GameState.cpp \
    -o xonix -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

### CMake Options

```bash
# Specify SFML location if not in default path
cmake .. -DSFML_DIR=/path/to/SFML/lib/cmake/SFML

# Build in release mode (optimized)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build with debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

## 📊 File Formats

### User Database (`users.txt`)
Each line contains user information separated by `|`:
```
username|password|email|nickname|playerID|registrationTime|score|totalPoints|wins|losses|eloRating|themeID|friends|requests
```

### Game Save Files (`.sav`)
Binary format containing:
- Player position and state
- Board configuration
- Enemy positions and directions
- Score and statistics
- Captured tiles list

### Matchmaking Queue (`matchmaking_queue.txt`)
Active players in matchmaking:
```
username|eloRating|queueTime|gameMode
```

## 🎓 Learning Outcomes

This project demonstrates:
1. **Data Structure Design**: Practical implementation of fundamental CS concepts
2. **Algorithm Efficiency**: Time and space complexity optimization
3. **Object-Oriented Programming**: Class hierarchies and encapsulation
4. **Game Development**: Real-time graphics, physics, and state management
5. **Software Architecture**: Modular design and separation of concerns
6. **File I/O**: Persistent data storage and retrieval
7. **Memory Management**: Dynamic allocation and proper cleanup

## 🐛 Known Issues

- Audio files need to be present in `sounds/` directory
- Image assets required in `images/` directory
- On some systems, fullscreen mode may need adjustment
- Matchmaking requires at least 2 players in queue

## 🚀 Future Enhancements

- [ ] Online multiplayer with networking
- [ ] More enemy types and behaviors
- [ ] Power-up variety (speed boost, shield, etc.)
- [ ] Custom map editor
- [ ] Replay system using move history
- [ ] Achievement system
- [ ] Global online leaderboard
- [ ] Mobile port (Android/iOS)

## 📝 Code Highlights

### Efficient User Authentication (O(1) lookup)
```cpp
// Hash table implementation in PlayerMap.h
int hash(string key) {
    int sum = 0;
    for (int i = 0; i < key.length(); i++) {
        sum += (int)key[i];
    }
    return sum % TABLE_SIZE;
}
```

### Self-Balancing Tree for Leaderboard
```cpp
// AVL rotations in LeaderboardAVL.h maintain O(log n) operations
AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}
```

### Priority-Based Matchmaking
```cpp
// MatchmakingHeap.h - Players with longer wait times get priority
float getPriority(time_t currentTime, const MatchCriteria& criteria) const {
    float waitTime = difftime(currentTime, queueTime);
    float normalizedWait = waitTime / 60.0f;
    float skillComponent = skillRating / 10000.0f;
    return (skillComponent * criteria.skillWeight) - 
           (normalizedWait * criteria.waitTimeWeight);
}
```

## 🤝 Contributing

This is an academic project, but suggestions and feedback are welcome! Feel free to:
- Report bugs via GitHub Issues
- Suggest new features
- Submit pull requests for improvements

## 📄 License

This project is created for educational purposes as part of a Data Structures course.

## 📧 Contact
- **Alishba Inam** - 24i-2036
- **Usman Ibrahim** - 24i-2038

- **Institution**: FAST National University

---

*Built with ❤️ using C++ and SFML*

**⭐ If you found this project helpful, please consider giving it a star!**
