# Marble Kingdoms - Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2025-11-02

### Initial Release 🎉

#### Added
- **Core Game Engine**
  - Turn-based simulation system
  - Game loop with 300ms turn delay
  - Win condition checking (elimination, 70% control, 500 turn limit)
  
- **Kingdom System**
  - 6-8 AI-controlled kingdoms
  - Unique names: Ruby, Sapphire, Emerald, Topaz, Amethyst, Aquamarine, Pearl, Onyx
  - Three AI strategies: Aggressive, Balanced, Defensive
  - Territory tracking and alive status
  
- **Map System**
  - Grid-based map with configurable dimensions
  - ANSI color rendering for terminal display
  - Adjacent cell queries for expansion
  - Territory counting per kingdom
  
- **Combat System**
  - Dice-based combat resolution (1d10)
  - Strategy-based modifiers (+2 attack for Aggressive, -1 defense for Defensive)
  - Neutral territory capture
  
- **Game Modes**
  - Small Game: 30x15 map, 4 kingdoms
  - Standard Game: 40x20 map, 6 kingdoms
  - Large Game: 60x30 map, 8 kingdoms
  
- **User Interface**
  - Interactive menu system
  - Real-time status display
  - Colored marble visualization
  - Game over screen with winner announcement
  
- **Build System**
  - Makefile for Unix systems
  - build.sh script for Linux/macOS
  - build.bat script for Windows
  - Cross-platform compilation support
  
- **Documentation**
  - Comprehensive README
  - Quick start guide
  - Game examples and visual documentation
  - Project summary with technical details
  - This changelog

#### Technical Details
- **Language**: C++11
- **Dependencies**: Standard Library only
- **Architecture**: Object-oriented with 5 main classes
- **Memory Management**: Smart pointers (unique_ptr)
- **Random Generation**: Mersenne Twister (mt19937)
- **Display**: ANSI escape codes for colors

#### Files Created
- `main.cpp` - Entry point and menu
- `Game.cpp/h` - Game engine
- `Map.cpp/h` - Grid management
- `Kingdom.cpp/h` - Kingdom logic
- `Cell.cpp/h` - Cell data structure
- `Makefile` - Build configuration
- `build.sh` - Unix build script
- `build.bat` - Windows build script
- `README.md` - Main documentation
- `MARBLE_KINGDOMS_README.md` - Full game documentation
- `QUICK_START.md` - Quick start guide
- `GAME_EXAMPLE.txt` - Visual examples
- `PROJECT_SUMMARY.md` - Technical summary
- `CHANGELOG.md` - This file

### Known Issues
- None reported

### Future Considerations
- Player-controlled kingdom mode
- Save/load game state
- Replay system
- Network multiplayer
- GUI version
- More AI strategies
- Special abilities
- Resource management

---

## Version History

### [1.0.0] - 2025-11-02
- Initial release with full game functionality

---

## Versioning

This project uses [Semantic Versioning](https://semver.org/):
- MAJOR version for incompatible API changes
- MINOR version for added functionality (backwards compatible)
- PATCH version for backwards compatible bug fixes

## Release Notes Format

Each release includes:
- **Added**: New features
- **Changed**: Changes to existing functionality
- **Deprecated**: Soon-to-be removed features
- **Removed**: Removed features
- **Fixed**: Bug fixes
- **Security**: Security vulnerability fixes

---

**Current Version**: 1.0.0  
**Status**: Stable  
**Last Updated**: November 2, 2025
