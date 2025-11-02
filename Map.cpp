#include "Map.h"
#include <iostream>
#include <iomanip>
#include <random>

Map::Map(int width, int height) : width(width), height(height) {
    grid.resize(height);
    for (int y = 0; y < height; y++) {
        grid[y].resize(width);
        for (int x = 0; x < width; x++) {
            grid[y][x] = Cell(x, y);
        }
    }
}

int Map::getWidth() const {
    return width;
}

int Map::getHeight() const {
    return height;
}

Cell& Map::getCell(int x, int y) {
    return grid[y][x];
}

const Cell& Map::getCell(int x, int y) const {
    return grid[y][x];
}

bool Map::isValidPosition(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void Map::initializeKingdoms(const std::vector<std::unique_ptr<Kingdom>>& kingdoms) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distX(width / 4, 3 * width / 4);
    std::uniform_int_distribution<> distY(height / 4, 3 * height / 4);
    
    for (const auto& kingdom : kingdoms) {
        int x, y;
        int attempts = 0;
        do {
            x = distX(gen);
            y = distY(gen);
            attempts++;
        } while (!grid[y][x].isNeutral() && attempts < 100);
        
        if (attempts < 100) {
            grid[y][x].setOwner(kingdom->getId());
            grid[y][x].setStrength(10);
        }
    }
}

std::string Map::getColorCode(int kingdomId) const {
    switch (kingdomId) {
        case 0: return "\033[91m";  // Red
        case 1: return "\033[94m";  // Blue
        case 2: return "\033[92m";  // Green
        case 3: return "\033[93m";  // Yellow
        case 4: return "\033[95m";  // Magenta
        case 5: return "\033[96m";  // Cyan
        case 6: return "\033[97m";  // White
        case 7: return "\033[90m";  // Gray
        default: return "\033[0m";  // Reset
    }
}

std::string Map::getResetCode() const {
    return "\033[0m";
}

void Map::display(const std::vector<std::unique_ptr<Kingdom>>& kingdoms) const {
    std::cout << "\n";
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            const Cell& cell = grid[y][x];
            if (cell.isNeutral()) {
                std::cout << "\033[90m.\033[0m";
            } else {
                std::cout << getColorCode(cell.getOwner()) << "●" << getResetCode();
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

std::vector<std::pair<int, int>> Map::getAdjacentCells(int x, int y) const {
    std::vector<std::pair<int, int>> adjacent;
    
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (isValidPosition(nx, ny)) {
            adjacent.push_back({nx, ny});
        }
    }
    
    return adjacent;
}

int Map::countTerritory(int kingdomId) const {
    int count = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (grid[y][x].getOwner() == kingdomId) {
                count++;
            }
        }
    }
    return count;
}
