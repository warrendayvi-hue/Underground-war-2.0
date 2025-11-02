# Getting Started with Marble Kingdoms

Welcome to Marble Kingdoms! This guide will help you compile and run the game in just a few minutes.

## Prerequisites

You need a C++ compiler installed on your system. Here's how to check and install:

### Linux (Ubuntu/Debian)
```bash
# Check if g++ is installed
g++ --version

# If not installed:
sudo apt update
sudo apt install g++ build-essential
```

### macOS
```bash
# Check if clang++ is installed
clang++ --version

# If not installed, install Xcode Command Line Tools:
xcode-select --install
```

### Windows

**Option 1: MinGW (Recommended)**
1. Download MinGW from [mingw-w64.org](https://www.mingw-w64.org/)
2. Install and add to PATH
3. Verify: `g++ --version`

**Option 2: Visual Studio**
1. Download Visual Studio Community (free)
2. Install "Desktop development with C++"
3. Use Developer Command Prompt

## Quick Start (3 Steps)

### Step 1: Navigate to the Game Directory
```bash
cd /path/to/marble_kingdoms
```

### Step 2: Compile the Game

**Linux/macOS:**
```bash
chmod +x build.sh
./build.sh
```

**Windows (MinGW):**
```bash
build.bat
```

**Manual Compilation:**
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
```

### Step 3: Run the Game
```bash
./marble_kingdoms        # Linux/macOS
marble_kingdoms.exe      # Windows
```

## First Game

1. When the menu appears, press `1` for Standard Game
2. Press Enter to start the simulation
3. Watch the colored marbles battle for territory!
4. The game ends automatically when a winner emerges

## Understanding What You See

### The Map
```
........●●●●●●●●●●●●●●●●
.......●●●●●●●●●●●●●●●●●
......●●●●●●●●●●●●●●●●●●
```
- `●` (colored) = Kingdom territory
- `.` (gray) = Neutral land

### The Status Display
```
Kingdom Status:
───────────────────────────────────────
● Ruby - Territory:  156 | Strategy: Aggressive
● Sapphire - Territory:  142 | Strategy: Balanced
```

### Colors in Terminal
Each kingdom has a unique color:
- 🔴 Red (Ruby)
- 🔵 Blue (Sapphire)
- 🟢 Green (Emerald)
- 🟡 Yellow (Topaz)
- 🟣 Magenta (Amethyst)
- 🔵 Cyan (Aquamarine)

## Game Modes Explained

### 1. Standard Game (Recommended for First Play)
- Map: 40 x 20 (800 cells)
- Kingdoms: 6
- Duration: 1-2 minutes
- Best for: Learning the game

### 2. Small Game (Quick Battles)
- Map: 30 x 15 (450 cells)
- Kingdoms: 4
- Duration: 30-60 seconds
- Best for: Quick games

### 3. Large Game (Epic Battles)
- Map: 60 x 30 (1800 cells)
- Kingdoms: 8
- Duration: 2-4 minutes
- Best for: Long strategic battles

## Troubleshooting

### Problem: "g++: command not found"
**Solution**: Install a C++ compiler (see Prerequisites above)

### Problem: Colors not showing
**Solution**: 
- Linux/macOS: Your terminal should support ANSI by default
- Windows: Use Windows Terminal or enable ANSI support
  ```bash
  # In PowerShell (as Admin):
  Set-ItemProperty HKCU:\Console VirtualTerminalLevel -Type DWORD 1
  ```

### Problem: Compilation errors
**Solution**:
1. Ensure all files are in the same directory
2. Check compiler version: `g++ --version` (need 4.8+)
3. Try manual compilation command above

### Problem: Game runs too fast/slow
**Solution**: Edit `Game.cpp` line ~60:
```cpp
std::this_thread::sleep_for(std::chrono::milliseconds(300));
//                                                      ^^^
// Change 300 to higher (slower) or lower (faster)
```

## Next Steps

### Learn the Strategies
- **Aggressive**: Fast expansion, high risk
- **Balanced**: Steady growth, reliable
- **Defensive**: Slow but safe

### Watch Multiple Games
Run several games to see different outcomes. The random combat and AI strategies make each game unique!

### Experiment with Settings
Try different game modes to see how map size affects gameplay.

## Advanced Usage

### Using Make
```bash
# Compile
make

# Compile and run
make run

# Clean build files
make clean

# Recompile everything
make clean && make
```

### Custom Compilation Flags
```bash
# Debug build (with symbols)
g++ -std=c++11 -g -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp

# Optimized build
g++ -std=c++11 -O3 -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp

# With all warnings
g++ -std=c++11 -Wall -Wextra -Wpedantic -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
```

## File Overview

### Essential Files (Don't Delete!)
- `main.cpp`, `Game.cpp/h`, `Map.cpp/h`, `Kingdom.cpp/h`, `Cell.cpp/h` - Source code
- `Makefile` - Build configuration
- `build.sh` / `build.bat` - Build scripts

### Documentation Files (Optional)
- `README.md` - Main readme
- `MARBLE_KINGDOMS_README.md` - Full documentation
- `QUICK_START.md` - Quick reference
- `GETTING_STARTED.md` - This file
- `GAME_EXAMPLE.txt` - Visual examples
- `PROJECT_SUMMARY.md` - Technical details
- `CHANGELOG.md` - Version history

## Getting Help

### Documentation
1. **Quick Reference**: See `QUICK_START.md`
2. **Full Manual**: See `MARBLE_KINGDOMS_README.md`
3. **Technical Details**: See `PROJECT_SUMMARY.md`
4. **Examples**: See `GAME_EXAMPLE.txt`

### Common Questions

**Q: Can I play as a kingdom?**  
A: Not in v1.0, but it's planned for future versions!

**Q: Can I save my game?**  
A: Not yet, but it's on the roadmap.

**Q: How do I make the game faster?**  
A: Reduce the sleep time in `Game.cpp` or choose a smaller map.

**Q: Can I add more kingdoms?**  
A: Yes! Edit `Game.cpp` and modify the `initializeKingdoms()` function.

**Q: Why does the same kingdom keep winning?**  
A: Combat is random! Try running multiple games. Aggressive strategies tend to win more often.

## Tips for Enjoyment

1. **Watch the patterns**: Notice how aggressive kingdoms expand quickly but may overextend
2. **Look for choke points**: Narrow passages create interesting battles
3. **Count territories**: Watch the status display to see who's winning
4. **Try all modes**: Each map size offers different gameplay
5. **Run multiple games**: Each game is unique due to random elements

## What's Next?

Once you're comfortable with the game:
- Read the full documentation for deeper understanding
- Experiment with modifying the code
- Try creating your own AI strategies
- Share your high scores and interesting games!

---

**Ready to play?** Run `./marble_kingdoms` and choose option 1!

**Need more help?** Check `MARBLE_KINGDOMS_README.md` for complete documentation.

**Enjoy the game!** 🎮
