#!/bin/bash

# Build script for Marble Kingdoms

echo "╔════════════════════════════════════════╗"
echo "║   Marble Kingdoms - Build Script      ║"
echo "╚════════════════════════════════════════╝"
echo ""

# Check for C++ compiler
if command -v g++ &> /dev/null; then
    COMPILER="g++"
    echo "✓ Found g++ compiler"
elif command -v clang++ &> /dev/null; then
    COMPILER="clang++"
    echo "✓ Found clang++ compiler"
elif command -v c++ &> /dev/null; then
    COMPILER="c++"
    echo "✓ Found c++ compiler"
else
    echo "✗ Error: No C++ compiler found!"
    echo "  Please install g++ or clang++"
    exit 1
fi

echo ""
echo "Compiling Marble Kingdoms..."
echo "Compiler: $COMPILER"
echo "Standard: C++11"
echo ""

# Compile the game
$COMPILER -std=c++11 -Wall -Wextra -O2 -o marble_kingdoms \
    main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "✓ Compilation successful!"
    echo ""
    echo "Run the game with: ./marble_kingdoms"
    echo ""
    
    # Ask if user wants to run the game
    read -p "Do you want to run the game now? (y/n): " -n 1 -r
    echo ""
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        ./marble_kingdoms
    fi
else
    echo "✗ Compilation failed!"
    exit 1
fi
