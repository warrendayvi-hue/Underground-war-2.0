# Marble Kingdoms - Quick Start Guide

## Installation & Running

### 1️⃣ Compile the Game

**Linux/macOS:**
```bash
chmod +x build.sh
./build.sh
```

**Windows:**
```bash
build.bat
```

**Using Make:**
```bash
make
./marble_kingdoms
```

**Manual:**
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
./marble_kingdoms
```

### 2️⃣ Choose Game Mode

When you run the game, you'll see a menu:

1. **Standard Game** - 40x20 map, 6 kingdoms (recommended)
2. **Small Game** - 30x15 map, 4 kingdoms (quick games)
3. **Large Game** - 60x30 map, 8 kingdoms (epic battles)
4. **Exit**

### 3️⃣ Watch the Battle!

The game runs automatically. Watch as colored marble kingdoms expand and fight for territory!

## Understanding the Display

### Map Symbols
- `●` (colored) - Kingdom territory
- `.` (gray) - Neutral/unclaimed land

### Kingdom Colors
- 🔴 Red - Ruby Kingdom
- 🔵 Blue - Sapphire Kingdom  
- 🟢 Green - Emerald Kingdom
- 🟡 Yellow - Topaz Kingdom
- 🟣 Magenta - Amethyst Kingdom
- 🔵 Cyan - Aquamarine Kingdom

### Status Display
Each turn shows:
- Kingdom name and color
- Territory count (number of cells owned)
- Strategy type (Aggressive/Balanced/Defensive)

## AI Strategies

**Aggressive** 🗡️
- Expands 3 cells per turn
- Gets +2 attack bonus in combat
- Fast expansion but may overextend

**Balanced** ⚖️
- Expands 2 cells per turn
- No combat modifiers
- Steady, reliable growth

**Defensive** 🛡️
- Expands 1 cell per turn
- Gets -1 defense penalty
- Slow but careful expansion

## Win Conditions

The game ends when:
1. Only one kingdom survives
2. A kingdom controls 70% of the map
3. 500 turns pass (winner = largest territory)

## Tips

- Aggressive kingdoms often dominate early game
- Defensive kingdoms can survive longer
- Watch for "choke points" where kingdoms meet
- Early expansion is crucial
- Combat is random but strategy affects odds

## Troubleshooting

**Colors not showing?**
- Use a terminal that supports ANSI colors
- On Windows, use Windows Terminal

**Game too fast/slow?**
- Edit `Game.cpp` and change the sleep duration:
  ```cpp
  std::this_thread::sleep_for(std::chrono::milliseconds(300));
  ```
  - Lower number = faster
  - Higher number = slower

**Compilation errors?**
- Ensure C++11 or later compiler
- Check all files are in same directory
- Try different compiler (g++, clang++, MSVC)

## Quick Commands

```bash
# Compile
./build.sh

# Run
./marble_kingdoms

# Clean build files
make clean

# Compile and run
make run
```

## Need More Help?

See the full documentation: [MARBLE_KINGDOMS_README.md](MARBLE_KINGDOMS_README.md)

---

**Enjoy the battle! May the best marble kingdom win! 🎮**
