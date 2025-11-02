# Marble Kingdoms

A strategic turn-based simulation game where AI-controlled marble kingdoms compete for territorial dominance on a grid-based map.

## Game Overview

Marble Kingdoms is a colorful strategy simulation where 6-8 different colored marble kingdoms battle for control of the map. Each kingdom has its own AI strategy and expands its territory turn by turn, engaging in combat when territories collide.

### Features

- **Multiple AI Kingdoms**: 6-8 kingdoms with unique colors (Ruby, Sapphire, Emerald, Topaz, Amethyst, Aquamarine, Pearl, Onyx)
- **Strategic AI**: Three different AI strategies:
  - **Aggressive**: Expands rapidly (3 cells per turn)
  - **Balanced**: Moderate expansion (2 cells per turn)
  - **Defensive**: Slow, careful expansion (1 cell per turn)
- **Combat System**: Kingdoms fight for contested territories with dice-based combat
- **Real-time Visualization**: Colorful ANSI terminal display with animated turns
- **Multiple Game Modes**: Small, Standard, and Large maps
- **Win Conditions**: 
  - Eliminate all opponents
  - Control 70% of the map
  - Highest territory after 500 turns

## Requirements

- C++ compiler with C++11 support (g++, clang++, or MSVC)
- Terminal with ANSI color support
- Linux, macOS, or Windows (with compatible terminal)

## Compilation

### Using Make (Linux/macOS)

```bash
make
```

Or to compile and run immediately:

```bash
make run
```

To clean build files:

```bash
make clean
```

### Manual Compilation

#### Linux/macOS:
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
```

#### Windows (MinGW):
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms.exe main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
```

#### Windows (MSVC):
```bash
cl /EHsc /std:c++11 /O2 main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp /Fe:marble_kingdoms.exe
```

## Running the Game

After compilation, run the executable:

```bash
./marble_kingdoms
```

On Windows:
```bash
marble_kingdoms.exe
```

## How to Play

1. **Start the game** and choose from the menu:
   - **Option 1**: Standard Game (40x20 map, 6 kingdoms)
   - **Option 2**: Small Game (30x15 map, 4 kingdoms)
   - **Option 3**: Large Game (60x30 map, 8 kingdoms)
   - **Option 4**: Exit

2. **Watch the simulation**: The game runs automatically, showing each turn with:
   - Colored marble territories (● symbols)
   - Kingdom status with territory counts
   - Real-time expansion and combat

3. **Game ends** when:
   - Only one kingdom remains
   - A kingdom controls 70% of the map
   - 500 turns have passed (winner = largest territory)

## Game Mechanics

### Territory Expansion
- Each kingdom expands into adjacent cells each turn
- Expansion rate depends on strategy (1-3 cells per turn)
- Neutral cells (shown as gray dots) are easily captured

### Combat
- When kingdoms meet, combat is resolved with random dice rolls (1-10)
- Aggressive kingdoms get +2 attack bonus
- Defensive kingdoms get -1 defense penalty (more cautious)
- Winner takes the contested cell

### Kingdom Colors
- 🔴 **Red** - Ruby Kingdom
- 🔵 **Blue** - Sapphire Kingdom
- 🟢 **Green** - Emerald Kingdom
- 🟡 **Yellow** - Topaz Kingdom
- 🟣 **Magenta** - Amethyst Kingdom
- 🔵 **Cyan** - Aquamarine Kingdom
- ⚪ **White** - Pearl Kingdom
- ⚫ **Gray** - Onyx Kingdom

## File Structure

```
marble_kingdoms/
├── main.cpp          # Entry point and menu system
├── Game.h/cpp        # Main game engine and simulation loop
├── Map.h/cpp         # Grid-based map with rendering
├── Kingdom.h/cpp     # Kingdom class with AI strategies
├── Cell.h/cpp        # Individual map cell
├── Makefile          # Build configuration
└── README.md         # This file
```

## Code Architecture

### Classes

**Cell**: Represents a single map cell
- Stores owner (kingdom ID)
- Stores strength value
- Position coordinates

**Kingdom**: Represents a marble kingdom
- Unique ID and name
- Color for display
- Territory count
- AI strategy
- Alive status

**Map**: Manages the game grid
- 2D grid of cells
- Rendering with ANSI colors
- Territory counting
- Adjacent cell queries

**Game**: Main game controller
- Game loop and turn processing
- AI decision making
- Combat resolution
- Win condition checking
- Status display

## Customization

### Modify Kingdom Count
Edit `Game.cpp` in the `initializeKingdoms()` function to change the number of kingdoms.

### Adjust Map Size
Modify the Game constructor parameters in `main.cpp`:
```cpp
Game game(width, height, numKingdoms);
```

### Change Expansion Speed
Edit the `expandKingdom()` function in `Game.cpp` to adjust expansion rates.

### Modify Combat System
Edit the combat logic in `Game.cpp` to change how battles are resolved.

### Adjust Turn Delay
Change the sleep duration in `Game.cpp`:
```cpp
std::this_thread::sleep_for(std::chrono::milliseconds(300));
```

## Tips for Watching

- Aggressive kingdoms (3 cells/turn) expand quickly but may overextend
- Defensive kingdoms (1 cell/turn) grow slowly but maintain strong borders
- Balanced kingdoms (2 cells/turn) offer a middle ground
- Watch for "choke points" where kingdoms meet
- Early expansion is crucial for long-term dominance

## Troubleshooting

### Colors not displaying
- Ensure your terminal supports ANSI escape codes
- On Windows, use Windows Terminal or enable ANSI support
- Try a different terminal emulator

### Compilation errors
- Ensure you have C++11 or later support
- Check that all source files are in the same directory
- Verify compiler is properly installed

### Game runs too fast/slow
- Adjust the sleep duration in `Game.cpp`
- Reduce map size for faster games
- Increase map size for longer games

## Future Enhancements

Possible additions:
- Player-controlled kingdom
- Save/load game state
- Replay system
- Statistics and graphs
- Network multiplayer
- Custom map editor
- More AI strategies
- Resource management
- Special abilities per kingdom

## License

This project is open source and available for educational purposes.

## Credits

Created as a demonstration of C++ game development, object-oriented design, and terminal-based visualization.

Enjoy watching the marble kingdoms battle for supremacy! 🎮
