# Sandbox Projects

This repository contains multiple projects:

## 1. Marble Kingdoms (C++ Game)

A strategic turn-based simulation game where AI-controlled marble kingdoms compete for territorial dominance on a grid-based map.

### Quick Start

**Linux/macOS:**
```bash
./build.sh
```

**Windows:**
```bash
build.bat
```

**Manual Compilation:**
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
./marble_kingdoms
```

### Game Features
- 6-8 AI-controlled marble kingdoms with unique colors
- Three AI strategies: Aggressive, Balanced, Defensive
- Real-time visualization with ANSI colors
- Turn-based territorial expansion and combat
- Multiple game modes (Small, Standard, Large)

📖 **Full documentation**: See [MARBLE_KINGDOMS_README.md](MARBLE_KINGDOMS_README.md)

### Files
- `main.cpp`, `Game.cpp/h`, `Map.cpp/h`, `Kingdom.cpp/h`, `Cell.cpp/h` - Game source code
- `Makefile` - Build configuration
- `build.sh` / `build.bat` - Build scripts for Linux/macOS and Windows
- `MARBLE_KINGDOMS_README.md` - Complete game documentation

---

## 2. Nations Roleplay 2 - Auto Paint Lands Protection Script (Lua)

A Lua script for Roblox's Nations Roleplay 2 game that automatically paints lands for protection.

### Features
- Automatic land detection and painting
- Configurable settings (delay, range, color)
- Runtime controls via console commands
- Debug mode for troubleshooting

### Installation
1. Copy the contents of `nations_roleplay_2_auto_paint.lua`
2. Paste it into your Roblox script executor
3. Execute the script

### Files
- `nations_roleplay_2_auto_paint.lua` - Main script

---

## License

These projects are provided as-is for educational purposes.
